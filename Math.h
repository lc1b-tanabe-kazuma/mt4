#pragma once
#define NOMINMAX
#define _USE_MATH_DEFINES
#include <cmath>
#include <assert.h>
#include <imgui.h>
#include <iostream>
#include <algorithm>
#include <Novice.h>

struct Matrix4x4 {
	float m[4][4];
};

struct Vector3 {
	float x;
	float y;
	float z;
};

// 四次元回転,
struct Quaternion {
	float x;
	float y;
	float z;
	float w;
};

// 02_14 29枚目 単項演算子オーバーロード
Vector3 operator+(const Vector3& v);
Vector3 operator-(const Vector3& v);

// 02_06のCameraControllerのUpdate/Reset関数で必要
const Vector3 operator+(const Vector3& lhv, const Vector3& rhv);

// 02_06 スライド29枚目で追加
const Vector3 operator*(const Vector3& v1, const float f);

// 代入演算子オーバーロード
Vector3& operator+=(Vector3& lhs, const Vector3& rhv);
Vector3& operator-=(Vector3& lhs, const Vector3& rhv);
Vector3& operator*=(Vector3& v, float s);
Vector3& operator/=(Vector3& v, float s);

// 代入演算子オーバーロード
Matrix4x4& operator*=(Matrix4x4& lhm, const Matrix4x4& rhm);

// 2項演算子オーバーロード
Matrix4x4 operator*(const Matrix4x4& m1, const Matrix4x4& m2);

// 長さ
float Length(const Vector3& v);

// 行列の加算
Matrix4x4 Add(const Matrix4x4& m1, const Matrix4x4& m2);

// 行列の減算
Matrix4x4 Subtract(const Matrix4x4& m1, const Matrix4x4& m2);

// 行列の積
Matrix4x4 Multiply(const Matrix4x4& m1, const Matrix4x4& m2);

// 逆行列
// 3x3行列式（余因子計算用）
float Det3(float a1, float a2, float a3,
	float b1, float b2, float b3,
	float c1, float c2, float c3);

Matrix4x4 Inverse(const Matrix4x4& m);

// 転置行列
Matrix4x4 Transepose(const Matrix4x4& m);

// 単位行列の作成
Matrix4x4 MakeIndetity4x4();

// 平行移動行列
Matrix4x4 MakeTransMatrix(const Vector3& v);

//拡大縮小行列
Matrix4x4 MakeScaleMatrix(const Vector3& v);

// 座標変換
Vector3 Transform(const Matrix4x4& m, const Vector3& v);

// X軸の回転行列
Matrix4x4 MakeRotXMatrix(float radian);

// Y軸の回転行列
Matrix4x4 MakeRotYMatrix(float radian);

// Z軸の回転行列
Matrix4x4 MakeRotZMatrix(float radian);

Matrix4x4 MakeRotateMatrix(const Vector3& rotate);

// 3次元アフィン変換行列
Matrix4x4 MakeAffineMatrix(const Vector3& scale, const Vector3& rotate, const Vector3& translate);

// 透視投影行列
Matrix4x4 MakePerspectiveFovMatrix(float fovY, float aspectRatio, float nearClip, float farClip);

// 正射影行列
Matrix4x4 MakeOrthographicMatrix(float left, float top, float right, float bottom, float nearClip, float farClip);

// ビューポート変換行列
Matrix4x4 MakeViewportMatrix(float left, float top, float width, float height, float mindepth, float maxDepth);

// クロス積
Vector3 Cross(const Vector3& v1, const Vector3& v2);

// ベクトルの加算
Vector3 VectorAdd(const Vector3& v1, const Vector3& v2);

// ベクトルの減算
Vector3 VectorSubtract(const Vector3& v1, const Vector3& v2);

// ベクトルの要素ごとの乗算
Vector3 VectorMultiply(const Vector3& v1, const Vector3& v2);

// ベクトルの正規化
Vector3 Normalize(const Vector3& v);

// スカラー倍
Vector3 ScalarMultiply(float scalar, const Vector3& v);

// 内積
float Dot(const Vector3& v1, const Vector3& v2);

Matrix4x4 MakeLookAtMatrix(Vector3 eye, Vector3 target, Vector3 up);

// 4x4の結果を表示する関数
void MatrixScreenPrintf(int x, int y, const Matrix4x4& m, const char* label);

Matrix4x4 MakeRotateAxisAngle(const Vector3& axis, float angle);

Matrix4x4 DirectionToDirection(const Vector3& form, const Vector3& to);

// 四次元の積
Quaternion QuaternionMultiply(const Quaternion& lhs, const Quaternion& rhs);

// 単位Quaternionを返す
Quaternion IdentityQuaternion();

// 共役四元数を返す
Quaternion Conjugate(const Quaternion& q);

// 四元数のノルムを返す
float Norm(const Quaternion& q);

// 四元数の正規化を返す
Quaternion Normalize(const Quaternion& q);

// 逆四元数を返す
Quaternion Inverse(const Quaternion& q);

// 任意軸回転四元数を返す
Quaternion MakeRotateAxisAngleQuaternion(const Vector3& axis, float angle);

// ベクトルを四元数で回転させる
Vector3 RotateVector(const Vector3& v, const Quaternion& q);

// Quaternionから回転行列を求める
Matrix4x4 QuaternionToMatrix(const Quaternion& q);

// 四次数を描画
void QuaternionScreenPrintf(int x, int y, const Quaternion& q, const char* label);

// vecctor3を描画
void VectorScreenPrintf(int x, int y, const Vector3& v, const char* label);

// 球面の線形補間
Quaternion Slerp(const Quaternion& q1, const Quaternion& q2, float t);