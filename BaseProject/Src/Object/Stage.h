#pragma once
#include <DxLib.h>

class Stage
{

public:

	static constexpr VECTOR DEFAULT_STAGE_SIZE = { 100.0f, 100.0f, 100.0f };
	static constexpr VECTOR DEFAULT_STAGE_POS = { 0.0f, 0.0f, 0.0f };

	// コンストラクタ
	Stage(void);

	// デストラクタ
	~Stage(void);

	// 初期処理
	void Init(void);

	// 更新処理
	void Update(void);

	// 描画処理
	void Draw(void);

	// 解放処理
	void Release(void);

	// モデルのハンドルID
	int GetModelId(void) const { return modelId_; };
private:

	// モデルのハンドルID
	int modelId_;

	// 大きさ
	VECTOR scales_;

	// 角度
	VECTOR angles_;

	// 座標
	VECTOR pos_;

};
