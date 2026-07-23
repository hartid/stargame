#include <windows.h>

// Макрос для определения нажатой клавиши
#define KEY_DOWN(vk_code) ((GetAsyncKeyState(vk_code) & 0x8000) ? 1 : 0)
extern HDC hdc;

// Базовый класс Location
class Location {
protected:
    int X; // Координата X
    int Y; // Координата Y
public:
    Location(int InitX, int InitY); // Конструктор
    virtual ~Location(); // Деструктор
    int GetX(); // Геттер
    int GetY();
    void SetX(int NewX); // Сеттер
    void SetY(int NewY);
};

// Интерфейс
class IShipParts {
public:
    virtual void ShowCockpit() = 0; // кабина
    virtual void ShowEngine() = 0; // двигатели
    virtual void ShowWeapons() = 0; // оружие
    virtual void ShowBody() = 0; // корпус
    virtual ~IShipParts() {} // деструктор
};

// Базовый класс для всех объектов
class GameObject : public Location {
protected:
    bool visible; // видимость
public:
    GameObject(int InitX, int InitY); // Конструктор
    virtual ~GameObject(); // Деструктор
    bool GetVisible(); 
    void SetVisible(bool NewVisible);
    virtual void Show(); // метод видимости
    virtual void Hide(); // метод скрытия
    void MoveTo(int NewX, int NewY); // метод передвижения
};

// Абстрактный класс для всех космических кораблей
class Spaceship : public GameObject, public IShipParts {
protected:
    int health; // здоровье
public:
    Spaceship(int InitX, int InitY); // конструктор
    virtual ~Spaceship(); // деструктор
    int GetHealth(); // получение здоровья
    void TakeDamage(int damage = 10); // получение урона
    void SetHealth(int hp); // установка здоровья
    virtual void Show() override; // метод видимости
    virtual void Shoot() = 0; // выстрел корабля
};

// Класс игрока
class Player : public Spaceship {
protected:
    int score;  // счет
    float scale; // масштаб
public:
    Player(int InitX, int InitY); // конструктор
    virtual ~Player(); // деструктор
    virtual void ShowCockpit() override; // кабина
    virtual void ShowEngine() override; // двигатели
    virtual void ShowWeapons() override; // оружие
    virtual void ShowBody() override; // корпус
    virtual void Shoot() override; // метод стрельбы
    int GetScore(); // получение очков
    void AddScore(int points); // добавление очков
};
// Класс синего корабля
class BluePlayer : public Player {
public:
    BluePlayer(int InitX, int InitY); // конструктор
    virtual ~BluePlayer(); // деструктор
    virtual void ShowCockpit() override; // кабина
    virtual void ShowEngine() override; // двигатели
    virtual void ShowWeapons() override; // оружие
    virtual void ShowBody() override; // корпус
};

// Класс красного корабля
class RedPlayer : public Player {
public:
    RedPlayer(int InitX, int InitY); // конструктор
    virtual ~RedPlayer(); // деструктор
    virtual void ShowCockpit() override; // кабина
    virtual void ShowEngine() override; // двигатели
    virtual void ShowWeapons() override; // оружие
    virtual void ShowBody() override; // корпус
};

// Класс золотого корабля
class GoldPlayer : public Player {
public:
    GoldPlayer(int InitX, int InitY); // конструктор
    virtual ~GoldPlayer(); // деструктор
    virtual void ShowCockpit() override; // кабина
    virtual void ShowEngine() override; // двигатели
    virtual void ShowWeapons() override; // оружие
    virtual void ShowBody() override; // корпус
};

// Класс зеленого корабля
class GreenPlayer : public Player {
public:
    GreenPlayer(int InitX, int InitY); // конструктор
    virtual ~GreenPlayer(); // деструктор
    virtual void ShowCockpit() override; // кабина
    virtual void ShowEngine() override; // двигатели
    virtual void ShowWeapons() override; // оружие
    virtual void ShowBody() override; // корпус
};

// Класс фиолетового корабля
class PurplePlayer : public Player {
public:
    PurplePlayer(int InitX, int InitY); // конструктор
    virtual ~PurplePlayer(); // деструктор
    virtual void ShowCockpit() override; // кабина
    virtual void ShowEngine() override; // двигатели
    virtual void ShowWeapons() override; // оружие
    virtual void ShowBody() override; // корпус
};

// Класс черного корабля
class BlackPlayer : public Player {
public:
    BlackPlayer(int InitX, int InitY); // конструктор
    virtual ~BlackPlayer(); // деструктор
    virtual void ShowCockpit() override; // кабина
    virtual void ShowEngine() override; // двигатели
    virtual void ShowWeapons() override; // оружие
    virtual void ShowBody() override; // корпус
};

// Класс врага
class Enemy : public Spaceship {
protected:
    int type; // тип врага
    float speed; // скорость
public:
    Enemy(int InitX, int InitY, int enemyType = 0); // конструктор
    virtual ~Enemy(); // деструктор
    int GetType(); // получение типа
    float GetSpeed(); // получение скорости
    void SetSpeed(float spd); // установка скорости
    virtual void Move(); // установка передвижения
    virtual void ShowCockpit() override; // кабина
    virtual void ShowEngine() override; // двигатели
    virtual void ShowWeapons() override; // оружие
    virtual void ShowBody() override; // корпус
    virtual void Shoot() override; // метод стрельбы
};

// Класс быстрого врага
class FastEnemy : public Enemy {
public:
    FastEnemy(int InitX, int InitY);
    virtual ~FastEnemy();
    virtual void ShowCockpit() override; // кабина
    virtual void ShowEngine() override; // двигатели
    virtual void ShowWeapons() override; // оружие
    virtual void ShowBody() override; // корпус
    virtual void Move() override;
};

// Класс стреляющего врага
class ShootingEnemy : public Enemy {
protected:
    int shootCooldown;
public:
    ShootingEnemy(int InitX, int InitY);
    virtual ~ShootingEnemy();
    virtual void ShowCockpit() override; // кабина
    virtual void ShowEngine() override; // двигатели
    virtual void ShowWeapons() override; // оружие
    virtual void ShowBody() override; // корпус
    virtual void Shoot() override;
    void UpdateShooting(); // обновление стрельбы
};

// Класс пули
class Bullet : public GameObject {
protected:
    bool isPlayerBullet; // пуля игрока или нет
public:
    Bullet(int InitX, int InitY, bool playerBullet = true); // конструктор
    virtual ~Bullet(); // деструктор
    bool IsPlayerBullet(); // проверка привязанности пули
    virtual void Show() override; // метод видимости
    virtual void Hide() override; // метод скрытия
    void Move(); // метод движения
};

// Класс улучшений
class Upgrade : public GameObject {
protected:
    int type;  // тип улучшения
public:
    Upgrade(int InitX, int InitY, int upgradeType = 0); // конструктор
    virtual ~Upgrade(); // деструктор
    int GetType(); // получение типа
    virtual void Show() override; // метод видимости
    virtual void Hide() override; // метод скрытия
    void Move(); // метод передвижения
};

// Функции игры
void DrawHUD(int health, int score); // Отрисовка здоровья, счета
bool CheckCollision(int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2); // Колизия