/* Orthographic ray caster that prepares solid shapes for a pencil drawing.
 *
 * Reads a scene from standard input, as written by renderer.py, and writes LAYERS floats per
 * pixel to standard output. Empty pixels have material and part -1 and depth EMPTY_DEPTH.
 */
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

enum { NORMAL_X, NORMAL_Y, NORMAL_Z, DEPTH, MATERIAL, PART, GRAIN, PLY, SHADOW, LAYERS };
enum { TILE = 24, MAX_PLANES = 10 };

static const float EMPTY_DEPTH = 1e6f;
static const float INFINITE = 1e30f;
static const float PARALLEL = 1e-7f;
static const float START_DISTANCE = 5000; /* from the target to the plane where rays start */
static const float SURFACE_OFFSET = 0.3f; /* keeps a shadow ray from hitting its own surface */

typedef struct { float x, y, z; } Vector;
typedef struct { Vector normal; float distance; } Plane;
typedef struct { Vector origin, axis; float radius; } Hole;
typedef struct {
  bool isCylinder, hasGrain;
  int part, material, planeCount, holeCount;
  Vector plyDirection, center;
  float boundingRadius;
  Plane planes[MAX_PLANES];
  Vector origin, axis; /* of a cylinder */
  float radius, length;
  Hole *holes;
} Shape;
typedef struct { Vector forward, right, up, target, light; float scale, centerX, centerY; } View;
typedef struct { float near, far; Vector normal; } Interval;
typedef struct { float distance; Vector normal; } Hit;

static View view;
static int width, height, partCount, shapeCount;
static Vector *partOffsets;
static Shape *shapes;

static inline Vector add(Vector a, Vector b) { return (Vector){a.x + b.x, a.y + b.y, a.z + b.z}; }
static inline Vector subtract(Vector a, Vector b) { return (Vector){a.x - b.x, a.y - b.y, a.z - b.z}; }
static inline Vector scaled(Vector a, float s) { return (Vector){a.x * s, a.y * s, a.z * s}; }
static inline float dot(Vector a, Vector b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline Vector along(Vector origin, Vector direction, float t) { return add(origin, scaled(direction, t)); }
static inline Vector perpendicular(Vector a, Vector axis) { return subtract(a, scaled(axis, dot(a, axis))); }

/* ---- Input ---- */

static float readFloat(void) {
  float value;
  if (scanf("%f", &value) != 1) {
    fprintf(stderr, "renderer: unexpected end of the scene\n");
    exit(EXIT_FAILURE);
  }
  return value;
}
static int readInt(void) { return (int)readFloat(); }
static Vector readVector(void) {
  const float x = readFloat(), y = readFloat(), z = readFloat();
  return (Vector){x, y, z};
}

static void readShape(Shape *shape) {
  shape->isCylinder = readInt();
  shape->part = readInt();
  shape->material = readInt();
  shape->hasGrain = readInt();
  shape->plyDirection = readVector();
  shape->center = readVector();
  shape->boundingRadius = readFloat();
  if (shape->isCylinder) {
    shape->origin = readVector();
    shape->axis = readVector();
    shape->radius = readFloat();
    shape->length = readFloat();
  } else {
    shape->planeCount = readInt();
    if (shape->planeCount > MAX_PLANES) exit(EXIT_FAILURE);
    for (int i = 0; i < shape->planeCount; i++) {
      shape->planes[i].normal = readVector();
      shape->planes[i].distance = readFloat();
    }
  }
  shape->holeCount = readInt();
  shape->holes = calloc(shape->holeCount + 1, sizeof(Hole));
  for (int i = 0; i < shape->holeCount; i++) {
    shape->holes[i].origin = readVector();
    shape->holes[i].axis = readVector();
    shape->holes[i].radius = readFloat();
  }
}

static void readScene(void) {
  width = readInt();
  height = readInt();
  view.forward = readVector();
  view.right = readVector();
  view.up = readVector();
  view.target = readVector();
  view.light = readVector();
  view.scale = readFloat();
  view.centerX = readFloat();
  view.centerY = readFloat();
  partCount = readInt();
  shapeCount = readInt();
  partOffsets = calloc(partCount, sizeof *partOffsets);
  shapes = calloc(shapeCount, sizeof *shapes);
  for (int i = 0; i < partCount; i++) partOffsets[i] = readVector();
  for (int i = 0; i < shapeCount; i++) readShape(&shapes[i]);
}

/* ---- Intersection ---- */

static bool crossPrism(const Shape *shape, Vector origin, Vector direction, Interval *inside) {
  for (int i = 0; i < shape->planeCount; i++) {
    const Plane *plane = &shape->planes[i];
    const float speed = dot(plane->normal, direction);
    const float room = plane->distance - dot(plane->normal, origin);
    if (fabsf(speed) < PARALLEL) {
      if (room < 0) return false;
    } else if (speed > 0) {
      inside->far = fminf(inside->far, room / speed);
    } else if (room / speed > inside->near) {
      inside->near = room / speed;
      inside->normal = plane->normal;
    }
  }
  return true;
}

static bool crossCylinder(const Shape *shape, Vector origin, Vector direction, Interval *inside) {
  const Vector offset = subtract(origin, shape->origin);
  const Vector flatDirection = perpendicular(direction, shape->axis), flatOffset = perpendicular(offset, shape->axis);
  const float a = dot(flatDirection, flatDirection), b = dot(flatDirection, flatOffset);
  const float c = dot(flatOffset, flatOffset) - shape->radius * shape->radius;
  if (a > 1e-9f) {
    const float discriminant = b * b - a * c;
    if (discriminant <= 0) return false;
    inside->near = (-b - sqrtf(discriminant)) / a;
    inside->far = (-b + sqrtf(discriminant)) / a;
    inside->normal = scaled(along(flatOffset, flatDirection, inside->near), 1 / shape->radius);
  } else if (c > 0) {
    return false;
  }

  const float speed = dot(direction, shape->axis), start = dot(offset, shape->axis);
  if (fabsf(speed) < PARALLEL) return start >= 0 && start <= shape->length;
  const float atStart = -start / speed, atEnd = (shape->length - start) / speed;
  if (fminf(atStart, atEnd) > inside->near) {
    inside->near = fminf(atStart, atEnd);
    inside->normal = scaled(shape->axis, speed > 0 ? -1 : 1);
  }
  inside->far = fminf(inside->far, fmaxf(atStart, atEnd));
  return true;
}

/* Finds where a ray that starts inside a hole reaches its wall. False when it starts outside. */
static bool reachHoleWall(const Hole *hole, Vector origin, Vector direction, Hit *wall) {
  const Vector flatDirection = perpendicular(direction, hole->axis);
  const Vector flatOffset = perpendicular(subtract(origin, hole->origin), hole->axis);
  const float c = dot(flatOffset, flatOffset) - hole->radius * hole->radius;
  if (c >= 0) return false;
  const float a = dot(flatDirection, flatDirection), b = dot(flatDirection, flatOffset);
  wall->distance = a < 1e-9f ? INFINITE : (-b + sqrtf(b * b - a * c)) / a;
  wall->normal = scaled(along(flatOffset, flatDirection, wall->distance), -1 / hole->radius);
  return true;
}

static bool intersect(const Shape *shape, Vector farOrigin, Vector direction, Hit *hit) {
  /* Calculating close to the shape keeps the numbers small, which prevents rounding errors. */
  const float skipped = dot(subtract(shape->center, farOrigin), direction);
  const Vector origin = along(farOrigin, direction, skipped);
  Interval inside = {-INFINITE, INFINITE, {0, 0, 0}};
  const bool crosses = shape->isCylinder ? crossCylinder(shape, origin, direction, &inside)
                                         : crossPrism(shape, origin, direction, &inside);
  if (!crosses || inside.near > inside.far || skipped + inside.near < 0.05f) return false;

  *hit = (Hit){skipped + inside.near, inside.normal};
  for (int i = 0; i < shape->holeCount; i++) {
    Hit wall;
    if (!reachHoleWall(&shape->holes[i], along(origin, direction, inside.near), direction, &wall)) continue;
    *hit = (Hit){skipped + inside.near + wall.distance, wall.normal};
    return inside.near + wall.distance < inside.far; /* otherwise the ray leaves through the hole */
  }
  return true;
}

/* ---- Surface ---- */

static float hash(int x, int y) {
  unsigned n = (unsigned)x * 374761393u + (unsigned)y * 668265263u;
  n = (n ^ (n >> 13)) * 1274126177u;
  return (n & 0xffff) / 65535.f;
}
static float smooth(float t) { return t * t * (3 - 2 * t); }
static float mix(float a, float b, float t) { return a * (1 - t) + b * t; }
static float noise(float x, float y) {
  const int column = floorf(x), row = floorf(y);
  const float u = smooth(x - column), v = smooth(y - row);
  return mix(mix(hash(column, row), hash(column + 1, row), u), mix(hash(column, row + 1), hash(column + 1, row + 1), u), v);
}

/* Edges of plywood show their layers. */
static bool showsPly(const Shape *shape, Vector normal) {
  return dot(shape->plyDirection, shape->plyDirection) > 0 && fabsf(dot(normal, shape->plyDirection)) < 0.5f;
}
static bool isPlyLine(const Shape *shape, Vector point) {
  return fmodf(dot(point, shape->plyDirection) + 1000, 3) < 0.7f;
}
static bool isGrainLine(const Shape *shape, Vector point, Vector normal) {
  const bool isSideFace = fabsf(normal.x) > 0.8f;
  const float u = (isSideFace ? point.z : point.x) + shape->part * 137; /* different grain for every part */
  const float v = isSideFace ? point.y : point.y * 0.8f + point.z * 0.6f;
  const float rings = noise(u / 220, v / 22) * 7 + noise(u / 60, v / 9) * 1.2f;
  return rings - floorf(rings) < 0.07f && noise(u / 90 + 7, v / 14) > 0.45f;
}

/* Parts only cast shadows on themselves: they are not really next to each other. */
static bool isInShadow(const Shape *shape, Vector point, Vector normal) {
  if (dot(normal, view.light) <= 0) return false; /* faces away from the light, so it is dark already */
  const Vector start = along(point, normal, SURFACE_OFFSET);
  for (int i = 0; i < shapeCount; i++) {
    Hit hit;
    if (shapes[i].part == shape->part && intersect(&shapes[i], start, view.light, &hit)) return true;
  }
  return false;
}

/* ---- Image ---- */

static void renderPixel(int x, int y, const int *candidates, int candidateCount, float *pixel) {
  pixel[DEPTH] = EMPTY_DEPTH;
  pixel[MATERIAL] = pixel[PART] = -1;

  const Vector onTarget = add(view.target, add(scaled(view.right, (x - view.centerX) / view.scale),
                                               scaled(view.up, (view.centerY - y) / view.scale)));
  const Vector origin = along(onTarget, view.forward, -START_DISTANCE);
  const Shape *shape = NULL;
  Hit nearest = {INFINITE, {0, 0, 0}};
  for (int i = 0; i < candidateCount; i++) {
    Hit hit;
    if (!intersect(&shapes[candidates[i]], origin, view.forward, &hit) || hit.distance >= nearest.distance) continue;
    nearest = hit;
    shape = &shapes[candidates[i]];
  }
  if (!shape) return;

  const Vector point = along(origin, view.forward, nearest.distance);
  const Vector pointOnPart = subtract(point, partOffsets[shape->part]);
  pixel[NORMAL_X] = nearest.normal.x;
  pixel[NORMAL_Y] = nearest.normal.y;
  pixel[NORMAL_Z] = nearest.normal.z;
  pixel[DEPTH] = nearest.distance;
  pixel[MATERIAL] = shape->material;
  pixel[PART] = shape->part;
  pixel[SHADOW] = isInShadow(shape, point, nearest.normal);
  if (shape->hasGrain) {
    const bool ply = showsPly(shape, nearest.normal);
    pixel[PLY] = ply && isPlyLine(shape, pointOnPart);
    pixel[GRAIN] = !ply && isGrainLine(shape, pointOnPart, nearest.normal);
  }
}

static int findCandidates(int left, int top, int *candidates) {
  int count = 0;
  for (int i = 0; i < shapeCount; i++) {
    const Vector offset = subtract(shapes[i].center, view.target);
    const float x = view.centerX + dot(offset, view.right) * view.scale;
    const float y = view.centerY - dot(offset, view.up) * view.scale;
    const float radius = shapes[i].boundingRadius * view.scale;
    if (x + radius >= left && x - radius <= left + TILE && y + radius >= top && y - radius <= top + TILE) candidates[count++] = i;
  }
  return count;
}

static void renderTile(int left, int top, float *image) {
  int *candidates = malloc((shapeCount + 1) * sizeof *candidates);
  const int count = findCandidates(left, top, candidates);
  for (int y = top; y < top + TILE && y < height; y++) {
    for (int x = left; x < left + TILE && x < width; x++) {
      renderPixel(x, y, candidates, count, image + ((size_t)y * width + x) * LAYERS);
    }
  }
  free(candidates);
}

int main(void) {
  readScene();
  const size_t size = (size_t)width * height * LAYERS;
  float *image = calloc(size, sizeof *image);
  #pragma omp parallel for collapse(2) schedule(dynamic, 4)
  for (int top = 0; top < height; top += TILE) {
    for (int left = 0; left < width; left += TILE) renderTile(left, top, image);
  }
  return fwrite(image, sizeof *image, size, stdout) == size ? EXIT_SUCCESS : EXIT_FAILURE;
}
