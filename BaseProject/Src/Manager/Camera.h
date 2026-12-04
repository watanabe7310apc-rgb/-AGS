#pragma once
#include <DxLib.h>

class Player;
class Camera

{

public:
	// カメラの初期注視点
	static constexpr VECTOR DEFAULT_TARGET_POS =
	{ 0.0f, 0.0f, 0.0f };

	// 注視点からカメラ位置までの相対座標
	static constexpr VECTOR FOLLOW_CAMERA_LOCAL_POS =
	{ 0.0f, 30.0f, -250.0f };

	// 追従座標から注視点までの相対座標
	static constexpr VECTOR FOLLOW_TARGET_LOCAL_POS =
	{ 0.0f, 120.0f, 0.0f };
	

	// カメラモード
	enum class MODE
	{
		NONE,
		FIXED_POINT,    // 定点カメラ
		FREE,           // フリーモード
		FOLLOW,         // 追従モード
	};
	// カメラの初期位置
	static constexpr VECTOR DEFAULT_POS = 
		{ 0.0f, 600.0f, -800.0f };

	// カメラの初期角度
	static constexpr VECTOR DEFAULT_ANGLES = 
		{ 15.0f * DX_PI_F / 180.0f, 0.0f, 0.0f };

	// カメラクリップ：NEAR
	static constexpr float CAMERA_NEAR = 3.0f;

	// カメラクリップ：FAR
	static constexpr float CAMERA_FAR = 5000.0f;

	// カメラスピード(移動)
	static constexpr float SPEED_MOVE = 10.0f;

	// カメラスピード(度)
	static constexpr float SPEED_ANGLE_DEG = 3.0f;

	// カメラスピード(ラジアン)左右
	static constexpr float SPEED_ANGLE_RAD =
		SPEED_ANGLE_DEG * DX_PI_F / 180.0f;

	// カメラスピード(ラジアン)上下
	static constexpr float SPEED_ANGLE_RAD_X =
		-SPEED_ANGLE_DEG * DX_PI_F / 180.0f;

	// カメラのX回転上限度角
	static constexpr float LIMIT_X_UP_RAD =
		40.0f * (DX_PI_F / 180.0f);

	static constexpr float LIMIT_X_DW_RAD =
	10.0f * (DX_PI_F / 180.0f);


	// コンストラクタ
	Camera(void);

	// デストラクタ
	~Camera(void);

	// 初期化
	void Init(void);

	// 更新
	void Update(void);

	// 描画前のカメラ設定
	void SetBeforeDraw(void);

	// デバッグ用描画
	void DrawDebug(void);

	// 解放
	void Release(void);

	// モードの変更
	void ChangeMode(MODE mode) { mode_ = mode; }

	// 追従対象の設定
	void SetFollow(Player* follow);

	// カメラ角度(rad)の取得
	const VECTOR& GetAngles(void) const { return angles_; }
private:

	// カメラモード
	MODE mode_;

	// カメラの位置
	VECTOR pos_;

	// カメラ角度(rad)
	VECTOR angles_;

	Player* follow_;

	VECTOR targetPos_;

	void ProcessRot(void);

	// モードごとの更新
	void UpdateFixedPoint(void);
	void UpdateFree(void);
	void UpdateFollow(void);
};
