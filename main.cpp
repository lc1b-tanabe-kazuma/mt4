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

	Quaternion rote0 = MakeRotateAxisAngleQuaternion(Vector3{ 0.71f,0.71f,0.0f }, 0.3f);
	Quaternion rote1 = MakeRotateAxisAngleQuaternion(Vector3{ 0.71f,0.0f,0.71f }, 3.141592f);

	Quaternion interpo0 = Slerp(rote0, rote1, 0.0f);
	Quaternion interpo1 = Slerp(rote0, rote1, 0.3f);
	Quaternion interpo2 = Slerp(rote0, rote1, 0.5f);
	Quaternion interpo3 = Slerp(rote0, rote1, 0.7f);
	Quaternion interpo4 = Slerp(rote0, rote1, 1.0f);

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
		QuaternionScreenPrintf(0, kRowHeight, interpo0, "interpo0 t=0.0f");
		QuaternionScreenPrintf(200, kRowHeight, interpo1, "interpo1 t=0.3f");
		QuaternionScreenPrintf(400, kRowHeight, interpo2, "interpo2 t=0.5f");
		QuaternionScreenPrintf(600, kRowHeight, interpo3, "interpo3 t=0.7f");
		QuaternionScreenPrintf(800, kRowHeight, interpo4, "interpo4 t=1.0f");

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
