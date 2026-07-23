#include <windows.h>
#include <ctime>
#include <iostream>
using namespace std;

#include "Header.h"

// Максимальное количество объектов
const int MAX_ENEMIES = 50; // Максимум врагов
const int MAX_PLAYER_BULLETS = 100; // Макисмум пуль игрока
const int MAX_ENEMY_BULLETS = 100; // Максимум пуль врагов
const int MAX_UPGRADES = 10; // Максимум улучшений

int main() {
    srand(static_cast<unsigned int>(time(NULL))); // Инициализация генератора случайных чисел

    HWND hwnd = GetConsoleWindow(); // Дескриптор окна консоли
    if (hwnd == NULL) {
        cout << "Console Window Descriptor NOT FOUND!\n";
        return 1;
    }

    hdc = GetWindowDC(hwnd); // Контекст устройства для рисования
    if (hdc == 0) {
        cout << "Handle Device Context NOT FOUND!\n";
        return 2;
    }

    // Создаем базового игрока
    int playerX = 400; // Координата X
    int playerY = 500; // Координата Y
    Player* player = new Player(playerX, playerY); // Создание объекта
    player->Show(); // отрисовка игрока

    // Массивы объектов
    Enemy* enemies[MAX_ENEMIES] = { nullptr }; // массив врагов
    Bullet* playerBullets[MAX_PLAYER_BULLETS] = { nullptr }; // массив пуль игрока
    Bullet* enemyBullets[MAX_ENEMY_BULLETS] = { nullptr }; // массив пуль врагов
    Upgrade* upgrades[MAX_UPGRADES] = { nullptr }; // массив улучшений

    // Счетчики
    int enemyCount = 0; // подсчет врагов
    int playerBulletCount = 0; // подсчет пуль игрока
    int enemyBulletCount = 0; // подсчет пуль врагов
    int upgradeCount = 0; // подсчет улучшений

    // Таймеры
    int enemySpawnTimer = 0; // Таймер спавна врагов
    int enemyShootTimer = 0; // Таймер стрельбы врагов
    int upgradeSpawnTimer = 0; // Таймер спавна улучшений
    bool gameRunning = true; // Флаг работы игрового цикла

    // Главный игровой цикл
    while (gameRunning) {
        if (KEY_DOWN(VK_ESCAPE)) break; // Выход по нажатию ESC

        // Очистка экрана
        RECT rect = { 0, 0, 800, 600 };
        HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0)); 
        FillRect(hdc, &rect, blackBrush); 
        DeleteObject(blackBrush); 

        // Управление игроком с клавиатуры
        int Step = 10; // Шаг перемещения игрока

        if (KEY_DOWN(VK_LEFT)) {
            playerX -= Step; // Движение влево
        }
        if (KEY_DOWN(VK_RIGHT)) {
            playerX += Step; // Движение вправо
        }
        if (KEY_DOWN(VK_UP)) {
            playerY -= Step; // Движение вверх
        }
        if (KEY_DOWN(VK_DOWN)) {
            playerY += Step; // Движение вниз
        }

        // Границы движения игрока
        if (playerX < 15) {
            playerX = 15; // Левая граница
        }
        if (playerX > 785) {
            playerX = 785; // Правая граница
        }
        if (playerY < 60) {
            playerY = 60; // Верхняя граница
        }
        if (playerY > 500) {
            playerY = 500; // Нижняя граница
        }

        // Обновление позиции игрока
        player->Hide();
        player->MoveTo(playerX, playerY); 

        // Стрельба игрока
        static int shootDelay = 0; // Задержка между выстрелами
        if (KEY_DOWN(VK_SPACE)) {
            if (shootDelay <= 0 && playerBulletCount < MAX_PLAYER_BULLETS) {
                for (int i = 0; i < MAX_PLAYER_BULLETS; i++) {
                    if (playerBullets[i] == nullptr) {
                        playerBullets[i] = new Bullet(playerX, playerY - 20, true); // Создание пули игрока
                        playerBulletCount++;
                        break;
                    }
                }
                shootDelay = 10; // Установка задержки
            }
            shootDelay--; // Уменьшение задержки
        }

        // Спавн врагов
        enemySpawnTimer++;

        int enemyType = rand() % 3; // 0-обычный, 1-быстрый, 2-стреляющий
        int x = rand() % 750 + 25; // Случайная позиция по X
        if (enemySpawnTimer >= 20) { // Спавн каждые 20 кадров
            for (int i = 0; i < MAX_ENEMIES; i++) {
                if (enemies[i] == nullptr) {
                    switch (enemyType) {
                    case 0:
                        enemies[i] = new Enemy(x, 50); // Обычный враг
                        break;
                    case 1:
                        enemies[i] = new FastEnemy(x, 50); // Быстрый враг
                        break;
                    case 2:
                        enemies[i] = new ShootingEnemy(x, 50); // Стреляющий враг
                        break;
                    }
                    enemyCount++;
                    break;
                }
            }
            enemySpawnTimer = 0; // Сброс таймера
        }

        // Спавн улучшений
        upgradeSpawnTimer++;
        if (upgradeSpawnTimer >= 180 && upgradeCount < MAX_UPGRADES) { // Спавн каждые 180 кадров 
            int x = rand() % 700 + 50; // Случайная позиция X
            int type = rand() % 6; // Случайный тип улучшения

            for (int i = 0; i < MAX_UPGRADES; i++) {
                if (upgrades[i] == nullptr) {
                    upgrades[i] = new Upgrade(x, 50, type); // Создание улучшения
                    upgradeCount++;
                    break;
                }
            }
            upgradeSpawnTimer = 0; // Сброс таймера
        }

        // Стрельба врагов
        enemyShootTimer++;
        if (enemyShootTimer >= 90 && enemyCount > 0 && enemyBulletCount < MAX_ENEMY_BULLETS) {
            int aliveCount = 0; // Количество живых врагов
            int aliveIndices[MAX_ENEMIES]; // Индексы живых врагов

            for (int i = 0; i < MAX_ENEMIES; i++) {
                if (enemies[i] != nullptr) {
                    aliveIndices[aliveCount] = i;
                    aliveCount++;
                }
            }

            if (aliveCount > 0) {
                int shooterIndex = aliveIndices[rand() % aliveCount]; // Случайный враг для стрельбы

                for (int i = 0; i < MAX_ENEMY_BULLETS; i++) {
                    if (enemyBullets[i] == nullptr) {
                        enemyBullets[i] = new Bullet(
                            enemies[shooterIndex]->GetX(),
                            enemies[shooterIndex]->GetY() + 10,
                            false
                        ); // Создание пули врага
                        enemyBulletCount++;
                        break;
                    }
                }
            }
            enemyShootTimer = 0; // Сброс таймера
        }

        // Обновление врагов
        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (enemies[i] != nullptr) {
                enemies[i]->Move(); // Движение врага
                enemies[i]->Show(); // Отрисовка врага

                if (enemies[i]->GetY() > 600) { // Враг вышел за нижнюю границу
                    enemies[i]->Hide(); // Скрытие врага
                    delete enemies[i]; // Освобождение памяти
                    enemies[i] = nullptr;
                    enemyCount--;
                }
            }
        }

        // Обновление улучшений
        for (int i = 0; i < MAX_UPGRADES; i++) {
            if (upgrades[i] != nullptr) {
                upgrades[i]->Move(); // Движение улучшения
                upgrades[i]->Show(); // Отрисовка улучшения

                // Проверка столкновения с игроком
                if (CheckCollision(upgrades[i]->GetX() - 8, upgrades[i]->GetY() - 8, 16, 16,
                    playerX - 15, playerY - 20, 30, 35)) {

                    int upgradeType = upgrades[i]->GetType(); // Получение типа улучшения
                    Player* newPlayer = nullptr; // Новый объект игрока

                    // Создание нового корабля в зависимости от типа улучшения
                    switch (upgradeType) {
                    case 0: // Синий корабль
                        newPlayer = new BluePlayer(playerX, playerY);
                        break;
                    case 1: // Красный корабль
                        newPlayer = new RedPlayer(playerX, playerY);
                        break;
                    case 2: // Золотой корабль
                        newPlayer = new GoldPlayer(playerX, playerY);
                        break;
                    case 3: // Зеленый корабль
                        newPlayer = new GreenPlayer(playerX, playerY);
                        break;
                    case 4: // Фиолетовый корабль
                        newPlayer = new PurplePlayer(playerX, playerY);
                        break;
                    case 5: // Черный корабль
                        newPlayer = new BlackPlayer(playerX, playerY);
                        break;
                    }

                    if (newPlayer) {
                        // Копирование состояния от старого игрока
                        newPlayer->SetHealth(player->GetHealth()); // Здоровье
                        newPlayer->AddScore(player->GetScore()); // Счет

                        // Замена старого игрока на нового
                        player->Hide(); // Скрытие старого игрока
                        delete player; // Удаление старого игрока
                        player = newPlayer; // Присвоение нового игрока
                        player->Show(); // Отрисовка нового игрока
                    }

                    // Удаление собранного улучшения
                    upgrades[i]->Hide();
                    delete upgrades[i];
                    upgrades[i] = nullptr;
                    upgradeCount--;
                }

                // Проверка выхода улучшения за границы
                if (upgrades[i] != nullptr && upgrades[i]->GetY() > 600) {
                    upgrades[i]->Hide();
                    delete upgrades[i];
                    upgrades[i] = nullptr;
                    upgradeCount--;
                }
            }
        }

        // Обновление пуль игрока
        for (int i = 0; i < MAX_PLAYER_BULLETS; i++) {
            if (playerBullets[i] != nullptr) {
                playerBullets[i]->Move(); // Движение пули
                playerBullets[i]->Show(); // Отрисовка пули

                bool bulletRemoved = false; // Флаг удаления пули

                // Проверка столкновений пули с врагами
                for (int j = 0; j < MAX_ENEMIES; j++) {
                    if (enemies[j] != nullptr && playerBullets[i] != nullptr) {
                        if (CheckCollision(playerBullets[i]->GetX() - 1, playerBullets[i]->GetY() - 5, 2, 10,
                            enemies[j]->GetX() - 12, enemies[j]->GetY() - 8, 24, 16)) {

                            player->AddScore(10); // Увеличение счета на 10

                            // Уничтожение врага
                            enemies[j]->Hide();
                            delete enemies[j];
                            enemies[j] = nullptr;
                            enemyCount--;

                            // Удаление пули
                            playerBullets[i]->Hide();
                            delete playerBullets[i];
                            playerBullets[i] = nullptr;
                            playerBulletCount--;
                            bulletRemoved = true;
                            break;
                        }
                    }
                }

                // Удаление пули, вышедшей за верхнюю границу
                if (!bulletRemoved && playerBullets[i] != nullptr)
                {
                    if (playerBullets[i]->GetY() < 0) {
                        playerBullets[i]->Hide();
                        delete playerBullets[i];
                        playerBullets[i] = nullptr;
                        playerBulletCount--;
                    }
                }
            }
        }

        // Обновление пуль врагов
        for (int i = 0; i < MAX_ENEMY_BULLETS; i++) {
            if (enemyBullets[i] != nullptr) {
                enemyBullets[i]->Move(); // Движение пули
                enemyBullets[i]->Show(); // Отрисовка пули

                // Проверка столкновения с игроком
                if (CheckCollision(enemyBullets[i]->GetX() - 3, enemyBullets[i]->GetY() - 1, 6, 2,
                    playerX - 15, playerY - 20, 30, 35)) {

                    player->TakeDamage(); // Нанесение урона игроку

                    // Удаление пули
                    enemyBullets[i]->Hide();
                    delete enemyBullets[i];
                    enemyBullets[i] = nullptr;
                    enemyBulletCount--;

                    // Окончание игры, если здоровье ниже нуля
                    if (player->GetHealth() <= 0) {
                        gameRunning = false;
                    }
                    continue;
                }

                // Удаление пули, вышедшей за нижнюю границу
                if (enemyBullets[i]->GetY() > 600) {
                    enemyBullets[i]->Hide();
                    delete enemyBullets[i];
                    enemyBullets[i] = nullptr;
                    enemyBulletCount--;
                }
            }
        }

        // Проверка столкновений игрока с врагами
        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (enemies[i] != nullptr) {
                if (CheckCollision(playerX - 15, playerY - 20, 30, 35,
                    enemies[i]->GetX() - 12, enemies[i]->GetY() - 8, 24, 16)) {

                    player->TakeDamage(); // Нанесение урона игроку

                    // Уничтожение врага
                    enemies[i]->Hide();
                    delete enemies[i];
                    enemies[i] = nullptr;
                    enemyCount--;

                    // Окончание игры, если здоровье ниже нуля
                    if (player->GetHealth() <= 0) {
                        gameRunning = false;
                    }
                }
            }
        }

        // Отрисовка игрока и интерфейса игры
        player->Show(); // Отрисовка игрока
        DrawHUD(player->GetHealth(), player->GetScore()); // Отрисовка здоровья и счета
        Sleep(16); // Задержка
    }

    // Очистка памяти после окончания игры
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i] != nullptr) {
            enemies[i]->Hide();
            delete enemies[i];
        }
    }

    for (int i = 0; i < MAX_PLAYER_BULLETS; i++) {
        if (playerBullets[i] != nullptr) {
            playerBullets[i]->Hide();
            delete playerBullets[i];
        }
    }

    for (int i = 0; i < MAX_ENEMY_BULLETS; i++) {
        if (enemyBullets[i] != nullptr) {
            enemyBullets[i]->Hide();
            delete enemyBullets[i];
        }
    }

    for (int i = 0; i < MAX_UPGRADES; i++) {
        if (upgrades[i] != nullptr) {
            upgrades[i]->Hide();
            delete upgrades[i];
        }
    }

    player->Hide(); // Скрытие игрока
    delete player; // Удаление игрока

    // Вывод сообщения об окончании игры
    cout << "\nGAME OVER!\n";
    cout << "Press Enter to exit";
    getchar(); // Ожидание нажатия Enter

    return 0;
}
