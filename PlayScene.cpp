#include "PlayScene.h"
#include "Player.h"
#include "Enemy.h"
#include "Engine/GameObject.h"
#include "Engine/SceneManager.h"

PlayScene::PlayScene(GameObject* parent)
	:GameObject(parent,"PlayScene")
{

}

PlayScene::~PlayScene()
{
}

void PlayScene::Initialize()
{
	//Playerのインスタンスを生成して、子オブジェクトに追加する
	/*Player* pPlayer = new Player(this);
	pPlayer->Initialize();
	childList_.push_back(pPlayer);*/

	Instantiate<Player>(this);
	/*Instantiate<Enemy>(this);*/
    // 敵を10体生成
    for (int i = 0; i < 10; i++)
    {
        Enemy* enemy = new Enemy(this);
		enemy->Initialize();
		// 敵の位置をかめらの中でランダムに設定
		float x = static_cast<float>(rand() % 200 - 100) / 10.0f; // -10.0fから10.0fの範囲
		float y = static_cast<float>(rand() % 200 - 100) / 10.0f; // -10.0fから10.0fの範囲
		float z = static_cast<float>(rand() % 200 + 50) / 10.0f;  // 5.0fから25.0fの範囲
		enemy->SetPosition(x, y, z);
		childList_.push_back(enemy);


    }
}

void PlayScene::Update()
{
    // 毎フレーム敵が残っているか確認
	bool enemiesRemaining = false;
	for (GameObject* child : childList_)
	{
		if (child->GetName() == "Enemy")
		{
			enemiesRemaining = true;
			break;
		}
	}
	// 敵が残っていなければシーンをクリアに変更
	if (!enemiesRemaining)
	{
		SceneManager* sceneManager = dynamic_cast<SceneManager*>(GetParent());
		if (sceneManager)
		{
			sceneManager->ChangeScene(SCENE_ID_CLEAR);
		}
	}

}

void PlayScene::Draw()
{
}

void PlayScene::Release()
{
}
