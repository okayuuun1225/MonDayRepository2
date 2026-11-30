#include "Enemy.h"
using namespace std;

Enemy::Enemy(const string& name) : name(name), hp(100)
{
	cout << name << "が出現した\n";
}

Enemy::~Enemy()
{
	cout << name << "は破棄されました\n";
}

void Enemy::Draw() const
{
	cout << "名前:" << name << "\n";
	cout << "HP:" << hp << "\n";
}

void Enemy::Damage(int damage)
{
    hp -= damage;

    // HPがマイナスにならないようにする
    if (hp < 0)
    {
        hp = 0;
    }
}

int Enemy::GetHp() const
{
    return hp;
}

bool Enemy::IsAlive() const
{
    return hp > 0;
}