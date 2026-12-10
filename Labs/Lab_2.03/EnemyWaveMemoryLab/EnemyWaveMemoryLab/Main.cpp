#include <iostream>
#include "Enemy.h"
#include "EnemyWave.h"

int main()
{
    std::cout << "Enemy wave memory lab\n";

    // 1. Single dynamic enemy.
    std::cout << "\nSingle dynamic enemy\n";

    Enemy* pEnemy{ new Enemy{} };

    std::cout << "Starting health: "
        << pEnemy->health() << '\n';

    pEnemy->takeDamage(30);

    std::cout << "After 30 damage: "
        << pEnemy->health() << '\n';

    delete pEnemy;
    pEnemy = nullptr;

    // 2. Raw dynamic array.
    std::cout << "\nRaw dynamic array\n";

    int enemyCount{ 3 };
    Enemy* pEnemies{ new Enemy[enemyCount] };

    pEnemies[0].takeDamage(25);
    pEnemies[1].takeDamage(100);
    pEnemies[2].takeDamage(60);

    int alive{ 0 };
    int total{ 0 };

    // Count living enemies.
    for (int i = 0; i < enemyCount; i++)
    {
        if (pEnemies[i].isAlive())
        {
            alive++;
        }
    }

    // Calculate total health.
    for (int i = 0; i < enemyCount; i++)
    {
        total += pEnemies[i].health();
    }

    // Print each enemy's health.
    for (int i = 0; i < enemyCount; i++)
    {
        std::cout << "Enemy " << i << " health: "
            << pEnemies[i].health() << '\n';
    }

    std::cout << "Alive enemies: " << alive << '\n';
    std::cout << "Total health: " << total << '\n';

    delete[] pEnemies;
    pEnemies = nullptr;

    // 3. Owned enemy wave.
    std::cout << "\nOwned wave\n";

    EnemyWave wave{ 3 };

    wave.damageEnemy(0, 25);
    wave.damageEnemy(1, 100);
    wave.damageEnemy(2, 60);

    std::cout << "Enemies: " << wave.count() << '\n';

    for (int i = 0; i < wave.count(); i++)
    {
        std::cout << "Enemy " << i << " health: "
            << wave.healthAt(i) << '\n';
    }

    std::cout << "Alive enemies: "
        << wave.aliveCount() << '\n';

    std::cout << "Total health: "
        << wave.totalHealth() << '\n';

    // 4. Invalid enemy wave.
    std::cout << "\nInvalid wave\n";

    EnemyWave invalid{ 8 };

    std::cout << "Enemies: "
        << invalid.count() << '\n';

    std::cout << "Total health: "
        << invalid.totalHealth() << '\n';

    return 0;
}