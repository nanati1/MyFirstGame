#include "ClearScene.h"
#include "Engine/SceneManager.h"
#include "Engine/Model.h"
#include "Engine/Input.h"

ClearScene::ClearScene(GameObject* parent)
	:GameObject(parent, "ClearScene")
{
}

ClearScene::~ClearScene()
{
}

void ClearScene::Initialize()
{
    // モデルの読み込み
    m_hModel = Model::Load("Oden.fbx");

    // トランスフォーム設定（位置など）
    Transform transform;
    transform.position_ = { 0.0f, -1.0f, 0.0f };
    transform.rotate_ = { 0.0f, 0.0f, 0.0f };
    transform.scale_ = { 1.0f, 1.0f, 1.0f };

    Model::SetTransform(m_hModel, transform);
}

void ClearScene::Update()
{

}

void ClearScene::Draw()
{
	//横並びで3体表示
	if (m_hModel >= 0)
	{
		for (int i = -1; i <= 1; i++)
		{
			Transform transform;
			transform.position_ = { static_cast<float>(i * 3), -1.0f, 0.0f };
			transform.rotate_ = { 0.0f, 0.0f, 0.0f };
			transform.scale_ = { 1.0f, 1.0f, 1.0f };
			Model::SetTransform(m_hModel, transform);
			Model::Draw(m_hModel);
		}
	}
}

void ClearScene::Release()
{
	Model::Release();
}
