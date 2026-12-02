#pragma once
#include <DxLib.h>

class AnimationController;

class ActorBase
{
public:

	ActorBase(void);

	virtual ~ActorBase(void);

	void Init(void);

	virtual void Update(void);

	virtual void Draw(void);

	virtual void Release(void);

	const VECTOR& GetPos(void) const;

protected:

	AnimationController* animationController_;

	int animType_;

	int modelId_;

	VECTOR scales_;

	VECTOR angles_;

	VECTOR localAngles_;

	VECTOR pos_;

	virtual void InitLoad(void) = 0;

	virtual void InitTransform(void) = 0;

	void InitTransformPost(void);

	virtual void InitAnimation(void) = 0;

	virtual void InitPost(void) = 0;

	void SetPos(const VECTOR& pos);

};

