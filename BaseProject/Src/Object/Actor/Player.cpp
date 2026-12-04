#include "../../Application.h"
#include "../../Utility/AsoUtility.h"
#include "../../Manager/InputManager.h"
#include "../../Manager/SceneManager.h"
#include "../../Manager/Camera.h"
#include "./../Common/AnimationController.h"
#include "../../Utility/MatrixUtility.h"
#include "Player.h"

Player::Player(void)
{
}

Player::~Player(void)
{
}

void Player::Init(void)
{


	InitLoad();          // リソースロード
	InitTransform();     // Transform初期化
	InitTransformPost(); // 大きさ・回転・座標のモデル設定

	// モデルアニメーション制御の初期化
	animationController_ = new AnimationController(modelId_);

	InitAnimation();     // アニメーションの初期化
	InitPost();          // 初期化後の個別処理
}

void Player::Update(void)
{
	if (!isguard_ && !isattack_&&!ispowerattack_)
	{
		// 移動処理
		ProcessMove();
		ProcessJump();
	}
	ProcessGuard();

	ProcessAttack();

	localAngles_ = { 0.0f, AsoUtility::Deg2RadF(180.0f), 0.0f };

	// 行列更新とアニメ更新は基底クラスに任せる
	ActorBase::Update();
}

void Player::Draw(void)
{
	MV1DrawModel(modelId_);
}

void Player::Release(void)
{

	// モデルのメモリ解放
	MV1DeleteModel(modelId_);

	// アニメーションコントローラの解放
	animationController_->Release();
	delete animationController_;

}

VECTOR Player::GetPos(void)
{
	return pos_;
}

void Player::SetPos(VECTOR pos)
{
	pos_ = pos;
}

void Player::CollisionStage(VECTOR pos)
{
	// 衝突判定に指定座標に押し戻す
	pos_ = pos;
	jumpPow_ = 0.0f;
}

void Player::InitLoad(void)
{
	// モデルのロード
	modelId_ = MV1LoadModel(
		(Application::PATH_MODEL + "Player/Player.mv1").c_str());

}

void Player::InitTransform(void)
{
	scales_ = SCALES;
	angles_ = { 0.0f, 0.0f, 0.0f };
	localAngles_ = { 0.0f, AsoUtility::Deg2RadF(180.0f), 0.0f };
	pos_ = DEFAULT_POS;
}

void Player::InitAnimation(void)
{
	// 別のFBXファイルからアニメーションファイルを読み込み
	animationController_->Add(
		static_cast<int>(ANIM_TYPE::IDLE), 30.0f,
		(Application::PATH_MODEL + "Player/PlayerIdle.mv1").c_str());

	animationController_->Add(
		static_cast<int>(ANIM_TYPE::WALK), 30.0f,
		(Application::PATH_MODEL + "Player/PlayerRunning.mv1").c_str());

	animationController_->Add(
		static_cast<int>(ANIM_TYPE::GUARDSTART), 30.0f,
		(Application::PATH_MODEL + "Player/BlockStart.mv1").c_str());

	animationController_->Add(
		static_cast<int>(ANIM_TYPE::GUARD), 30.0f,
		(Application::PATH_MODEL + "Player/BlockIdle.mv1").c_str());

	animationController_->Add(
		static_cast<int>(ANIM_TYPE::SLASH), 50.0f,
		(Application::PATH_MODEL + "Player/Slash.mv1").c_str());
	animationController_->Add(
		static_cast<int>(ANIM_TYPE::SLASHEND), 50.0f,
		(Application::PATH_MODEL + "Player/SlashEnd.mv1").c_str());
	animationController_->Add(
		static_cast<int>(ANIM_TYPE::POWERSLASH), 30.0f,
		(Application::PATH_MODEL + "Player/PowerSlash.mv1").c_str());

	// 初期アニメーション再生
	animationController_->Play(static_cast<int>(ANIM_TYPE::IDLE));

}

void Player::InitPost(void)
{
	jumpPow_ = 0.0f;

}

void Player::ProcessMove(void)
{

	InputManager& ins = InputManager::GetInstance();

	// 移動方向を決める
	VECTOR moveDir = AsoUtility::VECTOR_ZERO;
	// ゲームパッドの接続数で処理を分ける
	if (GetJoypadNum() == 0)
	{
		if (ins.IsNew(KEY_INPUT_W)) { moveDir = AsoUtility::DIR_F; }
		if (ins.IsNew(KEY_INPUT_S)) { moveDir = AsoUtility::DIR_B; }
		if (ins.IsNew(KEY_INPUT_A)) { moveDir = AsoUtility::DIR_L; }
		if (ins.IsNew(KEY_INPUT_D)) { moveDir = AsoUtility::DIR_R; }
	}
	else
	{
		// 接続されているゲームパッド１の情報を取得
		InputManager::JOYPAD_IN_STATE padState =
			ins.GetJPadInputState(InputManager::JOYPAD_NO::PAD1);

		// アナログキーの入力値から方向を取得
		moveDir = ins.GetDirectionXZAKey(
			padState.AKeyLX, padState.AKeyLY);
	}
	if (AsoUtility::EqualsVZero(moveDir))
	{
		// 移動しないはIDLE
		animationController_->Play(static_cast<int>(ANIM_TYPE::IDLE));
	}
	else
	{
		// カメラの取得
		Camera* camera = SceneManager::GetInstance().GetCamera();

		// カメラ角度を取得
		const VECTOR& angles = camera->GetAngles();

		// カメラ角度のY軸のみ回転行列を作成(エースコンバット風のゲームを作るならx,z座標も書く)
		MATRIX mat = MGetIdent();
		mat = MMult(mat, MGetRotY(angles.y));

		// 入力方向をカメラ方向へ回転させる
		moveDir = VTransform(moveDir, mat);

		// 移動量を計算する(方向×スピード)
		VECTOR movePow = VScale(moveDir, SPEED_MOVE);
		
		// 移動処理(座標＋移動量)
		pos_ = VAdd(pos_, movePow);
		
		// モデルに座標を設定する
		MV1SetPosition(modelId_, pos_);

		// モデルを移動方向にY軸回転させるため、
		// 方向から角度(ラジアン)に変換する
		angles_.y = atan2f(moveDir.x, moveDir.z);

		// モデルに回転を設定する
		//MV1SetRotationXYZ(modelId_, angles_);

		// 移動するはWALK
		animationController_->Play(static_cast<int>(ANIM_TYPE::WALK));
	}

}

void Player::ProcessJump(void)
{
	//InputManager& ins = InputManager::GetInstance();

	//重力(加速度を速度に加算していく)
	jumpPow_ -= GRAVITY_POW;

	//ジャンプ判定
	//if (ins.IsTrgDown(KEY_INPUT_SPACE) && !isJump_)
	//{
	//	jumpPow_ = JUMP_POW;
	//	isJump_ = true;

	//	//ジャンプアニメーション再生
	//	animationController_->Play(static_cast<int>(ANIM_TYPE::JUMP), false);
	//}

	//プレイヤーの座標に移動量(速度、ジャンプ力)を加算する
	pos_.y += jumpPow_;

	//リスポーン処理
	//Respawn();

	//モデルに座標を設定する
	MV1SetPosition(modelId_, pos_);

}

void Player::ProcessGuard(void)
{
	InputManager& ins = InputManager::GetInstance();

	if (ins.IsNew(KEY_INPUT_G)||ins.IsPadBtnNew(InputManager::JOYPAD_NO::PAD1,InputManager::JOYPAD_BTN::TOP))
	{
		isguard_ = true;
	}
	if (ins.IsTrgUp(KEY_INPUT_G) || ins.IsPadBtnTrgUp(InputManager::JOYPAD_NO::PAD1, InputManager::JOYPAD_BTN::TOP))
	{
		isguard_ = false;
	}
	if (isguard_)
	{
		animationController_->Play(static_cast<int>(ANIM_TYPE::GUARD));
	}
}

void Player::ProcessAttack(void)
{
	InputManager& ins = InputManager::GetInstance();


	if (!isattack_ && !ispowerattack_ && ins.IsTrgDown(KEY_INPUT_F) || ins.IsPadBtnTrgDown(InputManager::JOYPAD_NO::PAD1, InputManager::JOYPAD_BTN::LEFT))
	{
		isattack_ = true;
	}
	else if (!isattack_ && !ispowerattack_ && ins.IsTrgDown(KEY_INPUT_H) || ins.IsPadBtnTrgDown(InputManager::JOYPAD_NO::PAD1, InputManager::JOYPAD_BTN::RIGHT))
	{
		ispowerattack_ = true;
	}
	if (isattack_)
	{
		animationController_->Play(static_cast<int>(ANIM_TYPE::SLASH), false);
	}
	else if (ispowerattack_)
	{
		animationController_->Play(static_cast<int>(ANIM_TYPE::POWERSLASH), false);

	}
	if (animationController_->IsEnd())
	{
		isattack_ = false;
		ispowerattack_ = false;
	}
}
