#define NOMINMAX
#define _USE_MATH_DEFINES
#include <cmath>
#include <assert.h>
#include <imgui.h>
#include <iostream>
#include <algorithm>
#include "Math.h"
#include <Novice.h>

const char kWindowTitle[] = "タナベ_カズマ";

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	Quaternion rote = MakeRotateAxisAngleQuaternion({ 1.0f,0.4f,-0.2f }, 0.45f);

	Vector3 pointY = { 2.1f,-0.9f,1.3f };

	Vector3 rotateByQ = RotateVector(pointY, rote);
	Vector3 rotateByM = Transform(QuaternionToMatrix(rote), pointY);

	int kRowHeight = 20;
	//int kColumnWidth = 60;

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		/// 四次数の表示
		QuaternionScreenPrintf(0, 0, rote, "Rotate");

		MatrixScreenPrintf(0, kRowHeight * 6, QuaternionToMatrix(rote), "Rotate Matrix");
		VectorScreenPrintf(0, kRowHeight * 12, rotateByQ, "Rotate by Q");
		VectorScreenPrintf(0, kRowHeight * 18, rotateByM, "Rotate by M");

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
