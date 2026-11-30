#include <iostream>
#include <memory>
#include <limits>
#include "Enemy.h"
using namespace std;

int main(void)
{
    // “G‚ğ3‘Ì¶¬‚µAshared_ptr‚Ì”z—ñ‚ÅŠÇ—‚·‚é
    shared_ptr<Enemy> enemies[3] =
    {
        make_shared<Enemy>("_"),
        make_shared<Enemy>("ƒXƒ‰ƒCƒ€"),
        make_shared<Enemy>("ƒSƒuƒŠƒ“")
    };

    // 1‘Ì‚Å‚à¶‘¶‚µ‚Ä‚¢‚éŠÔ‚ÍŒJ‚è•Ô‚·
    while (enemies[0]->IsAlive() ||
        enemies[1]->IsAlive() ||
        enemies[2]->IsAlive())
    {
        int number;

        cout << "\nUŒ‚‚·‚é“G‚ğ‘I‘ğ‚µ‚Ä‚­‚¾‚³‚¢i1`3j:";

        // ”šˆÈŠO‚ª“ü—Í‚³‚ê‚½ê‡
        if (!(cin >> number))
        {
            if (cin.eof())
            {
                return 0;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "”š‚ğ“ü—Í‚µ‚Ä‚­‚¾‚³‚¢B\n";
            continue;
        }

        // 1`3ˆÈŠO‚Ì”š‚ª“ü—Í‚³‚ê‚½ê‡
        if (number < 1 || number > 3)
        {
            cout << "1`3‚Ì”š‚ğ“ü—Í‚µ‚Ä‚­‚¾‚³‚¢B\n";
            continue;
        }

        // ‘I‘ğ‚µ‚½“G‚ªŒ‚”jÏ‚İ‚Ìê‡
        if (!enemies[number - 1]->IsAlive())
        {
            cout << "‚±‚Ì“G‚ÍŒ‚”jÏ‚İ‚Å‚·B\n";
            continue;
        }

        // ‘I‘ğ‚µ‚½“G‚É30ƒ_ƒ[ƒW‚ğ—^‚¦‚é
        enemies[number - 1]->Damage(30);

        // 3‘Ì‚·‚×‚Ä‚Ì“G‚Ìî•ñ‚ğ•\¦
        cout << "\n----- UŒ‚Œ‹‰Ê -----\n";

        for (int i = 0; i < 3; i++)
        {
            cout << i + 1 << "”Ô‚Ì“G\n";
            enemies[i]->Draw();
            cout << "\n";
        }
    }

    cout << "‚·‚×‚Ä‚Ì“G‚ğŒ‚”j‚µ‚Ü‚µ‚½I\n";
    cout << "ƒQ[ƒ€ƒNƒŠƒAI\n";

    return 0;
}