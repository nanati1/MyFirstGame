#include "Bullet.h"
#include "Engine/Model.h"
#include "Engine/SphereCollider.h"

Bullet::Bullet(GameObject* parent)
	:GameObject(parent, "Bullet"), hModel_(-1), life_(300)
{
}

Bullet::~Bullet()
{
}

void Bullet::Initialize()
{
	//モデルデータのロード
	hModel_ = Model::Load("oden.fbx");
	assert(hModel_ >= 0);

	//transform_.position_.z = 10.0f;
	transform_.scale_.x = 0.3f;
	transform_.scale_.y = 0.3f;
	transform_.scale_.z = 0.3f;
	

	SphereCollider* col = new SphereCollider(0.5f);
	AddCollider(col);
}

void Bullet::Update()
{
	//前方に進む
	transform_.position_.z += 1.0f;
	//寿命を減らす
	life_--;
	if (life_ <= 0)
	{
		//寿命が尽きたら削除する
		KillMe();
	}
}

void Bullet::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Bullet::Release()
{
}

void Bullet::onCollision(GameObject* pTarget)
{
	if (pTarget->GetName() == "Enemy")
	{
		//自分を削除する
		KillMe();
	}
}
