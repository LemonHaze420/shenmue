#include "shenmue.h"

#if SHENMUE_IS_DC && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)

typedef struct {
    float x, y, z;
} FacePoint;

typedef struct {
    FacePoint position, normal;
} FaceVertex;

typedef struct {
    const int *counts;
    const int *indices;
    const float *weights;
} FaceWeights;

typedef struct {
    const void *joints;
    const FaceWeights *weights;
    int vertexCount;
    const void *tracks[2];
    int jointCount;
    unsigned char *changed;
    FaceVertex *vertices;
    FacePoint *target;
    FacePoint *step;
} FaceMesh;

typedef struct {
    const void *joints;
    const void *weights;
    int vertexCount;
    const void *tracks[2];
    int jointCount;
    const void *keys;
} FaceAnimation;

extern void BuildFaceMorphDeltas(int frame, int count, const void *source, const void *target, const void *keys, const void *tracks, FacePoint *deltas);
extern void ApplyFaceMorphWeights(void *out, const FacePoint *base, const FacePoint *deltas, const FaceWeights *weights, int count);
extern void CompareFaceMorphPositions(int count, const FacePoint *first, const FacePoint *second, unsigned char *changed);

static FacePoint jointDeltas[25];

void PrepareFaceMorph(int frame, int next, FaceMesh *mesh, const FaceAnimation *animation, const FacePoint *base, FacePoint *positions) {
    BuildFaceMorphDeltas(frame, animation->jointCount, animation->joints, mesh->joints, animation->keys, animation->tracks[0], jointDeltas);
    ApplyFaceMorphWeights(positions, base, jointDeltas, mesh->weights, mesh->vertexCount);
    CompareFaceMorphPositions(mesh->vertexCount, positions, base, mesh->changed);
    BuildFaceMorphDeltas(next, animation->jointCount, animation->joints, mesh->joints, animation->keys, animation->tracks[1], jointDeltas);
    ApplyFaceMorphWeights(mesh->target, positions, jointDeltas, mesh->weights, mesh->vertexCount);
}

#endif
