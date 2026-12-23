// Step of the world: products of the matrices of the joints.
// File name: inferred (functions 0x4b5590..0x4b6b62).
#ifndef WORLDSTEP_H
#define WORLDSTEP_H

struct Vector4;

void Multiply2Sym(float *A, const float *B, const float *C, int p);		// 0x004b5590
void MultiplyAdd2Sym(float *A, const float *B, const float *C, int p);	// 0x004b5740
void GetRightSide(float *rhs, const float *J, const float *v, const float *c, float k, int m);	// 0x004b5910
void GetRightSide(float *rhs, const float *J1, const float *J2, const float *v, const float *c, float k, int m);	// 0x004b5aa0
void Multiply1(Vector4 *A, const Vector4 *B, const float *C, int q);		// 0x004b5d40

#endif
