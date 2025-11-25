#include "Player.h"
#include "Engine/Fbx.h"
#include "Engine/Model.h"
#include "ChildOden.h"
#include "Engine/Input.h"
#include "Bullet.h"
#include "Engine/Camera.h"

Player::Player(GameObject* parent)
	:GameObject(parent,"Player"),hModel(-1)
{

}

Player::~Player()
{
}

void Player::Initialize()
{
	/*pFbx_ = new Fbx;*/
	/*if (pFbx_ == nullptr)*/

	hModel = Model::Load("oden.fbx");
	assert(hModel >= 0);
	
	/*pFbx_->Load("Oden.fbx");*/
	transform_.scale_.x = 0.7f;
	transform_.scale_.y = 0.7f;
	transform_.scale_.z = 0.7f;

	//子オブジェクトにChildOdenを追加する
	pRChildOden_ = (ChildOden*)Instantiate<ChildOden>(this);
	pLChildOden_ = (ChildOden*)Instantiate<ChildOden>(this);
	pRChildOden_->SetPosition(2.0f, 1.0f, 0.0f);
	pLChildOden_->SetPosition(-2.0f, 1.0f, 0.0f);

	SphereCollider* col = new SphereCollider(0.5f);
	AddCollider(col);


}

void Player::Update()
{

	static float x = 0.0;
	float tx = sin(x) * 5.0f;
	x += 0.02f;
	//transform_.position_.x = tx;
	transform_.rotate_.y += 1.0f;


	if (Input::IsKey(DIK_RIGHT))
	{
		transform_.position_.x += 0.1f;
	}

	if (Input::IsKey(DIK_LEFT))
	{
		transform_.position_.x -= 0.1f;
	}
	if (Input::IsKey(DIK_UP))
	{
		transform_.position_.y += 0.1f;
	}
	if (Input::IsKey(DIK_DOWN))
	{
		transform_.position_.y -= 0.1f;
	}

	//弾の発射
	if (Input::IsKeyDown(DIK_SPACE))
	{
		GameObject* pBullet = Instantiate<Bullet>(GetParent());
		pBullet->SetPosition(transform_.position_);
	}
	
}

void Player::Draw()
{
	/*if (pFbx_)
	{
		pFbx_->Draw(transform_);
	}*/
	Model::SetTransform(hModel, transform_);
	Model::Draw(hModel);
}

void Player::Release()
{
	/*if (pFbx_)
	{
		pFbx_->Release();
		delete pFbx_;
		pFbx_ = nullptr;

	}*/
}
