#pragma once
#include "Engine/GameObject.h"


class Bullet :
    public GameObject
{
    int hModel_;    //モデル番号
    int life_;
public:
    //コンストラクタ
    Bullet(GameObject* parent);

    //デストラクタ
    ~Bullet();

    //初期化
    void Initialize() override;

    //更新
    void Update() override;

    //描画
    void Draw() override;

    //開放
    void Release() override;

    virtual void onCollision(GameObject* pTarget) override;
};

