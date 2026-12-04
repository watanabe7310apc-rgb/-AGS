#pragma once
#include <DxLib.h>
#include "ActorBase.h"

class AnimationController;

class Player : public ActorBase 
{

public:

	// アニメーション種別
	enum class ANIM_TYPE
	{
		IDLE,
		WALK,
		GUARDSTART,
		GUARD,
		SLASH,
		SLASHEND,
		POWERSLASH,
		MAX,
	};

	// モデルの大きさ
	static constexpr VECTOR SCALES = { 1.0f, 1.0f, 1.0f };

	// 初期位置
	static constexpr VECTOR DEFAULT_POS = { 0.0f, 10.0f, 0.0f };

	// 移動スピード
	static constexpr float SPEED_MOVE = 10.0f;

	// 地面衝突用線分の長さ
	static constexpr float COLLISION_LEN = 10.0f;

	//重力
	static constexpr float GRAVITY_POW = 0.8f;


	// コンストラクタ
	Player(void);

	// デストラクタ
	~Player(void);

	// 初期化
	void Init(void);

	// 更新
	void Update(void)override;

	// 描画
	void Draw(void)override;

	// 解放
	void Release(void)override;

	// 座標の取得
	VECTOR GetPos(void);

	// 座標の設定
	void SetPos(VECTOR pos);

	// 衝突判定に指定座標に押し戻す
	void CollisionStage(VECTOR pos);

protected:

	void InitLoad(void) override;

	void InitTransform(void) override;

	void InitAnimation(void) override;

	void InitPost(void) override;

private:

	// ジャンプ力
	float jumpPow_;

	bool parryend_=false;

	bool isattack_ = false;

	bool ispowerattack_ = false;

	bool isguard_ = false;


	// 移動処理
	void ProcessMove(void);
	void ProcessJump(void);
	void ProcessGuard(void);
	void ProcessAttack(void);

};
