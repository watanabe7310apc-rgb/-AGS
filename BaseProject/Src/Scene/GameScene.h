#pragma once
#include "SceneBase.h"
class Grid;
class Player;
class EnemyBase;
class Stage;

class GameScene : public SceneBase
{

public:

	// コンストラクタ
	GameScene(void);

	// デストラクタ
	~GameScene(void);

	// 初期化
	void Init(void) override;

	// 更新
	void Update(void) override;

	// 描画
	void Draw(void) override;

	// 解放
	void Release(void) override;

private:

	// デバッグ用グリッド線
	Grid* grid_;

	// プレイヤー
	Player* player_;

	EnemyBase* enemy_;

	// ステージ
	Stage* stage_;

	// 地面との衝突用線分
	VECTOR lineTopPos_;
	VECTOR lineDownPos_;

	// 衝突判定
	void Collision(void);

	// ステージとプレイヤーの衝突
	void CollisionStage(void);

};
