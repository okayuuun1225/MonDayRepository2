#pragma once
using namespace std;
#include <string>
#include <iostream>

class Enemy
{
public:
    Enemy(const string& name);
    ~Enemy();
    void Draw() const;
    void Damage(int damage);
    int GetHp() const;
    bool IsAlive() const;

private:
    string name;
    int hp;
};