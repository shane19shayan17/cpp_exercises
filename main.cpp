#include <iostream>
#include <string>
#include <cstdlib>

using namespace std;

enum class GameState
{
    PLAYING,
    WON,
    DEAD
};

struct Position
{
    int row = 0;
    int col = 0;
};

class Weapon
{
public:
    Weapon();
    Weapon(const string &name);
    Weapon(int damage, int capacity, int ammo);

    int get_damage() const;
    int get_ammo() const;
    bool has_ammo() const;
    void consume_bullet();
    void add_ammo(int amount);

private:
    int damage;
    int capacity;
    int ammo;
};

class Joel
{
public:
    Joel();
    Joel(int health, int base_power, const Weapon &weapon, Position position);

    int get_health() const;
    int get_ammo() const;
    Position get_position() const;
    bool is_alive() const;

    int attack();
    void take_damage(int damage);
    void heal(int amount);
    void reload(int amount);
    void move_to(Position target);

private:
    int health;
    int max_health;
    int base_power;
    Weapon weapon;
    Position position;
};

class Clicker
{
public:
    Clicker();
    Clicker(int id, int health, int power, Position position);

    int get_id() const;
    int get_health() const;
    int get_power() const;
    Position get_position() const;
    bool is_alive() const;

    void take_damage(int damage);
    void move_to(Position target);

private:
    int id;
    int health;
    int power;
    Position position;
};

class Game
{
public:
    Game(istream &in);
    Game(const Game &other);
    Game &operator=(const Game &other) = delete; 
    ~Game();

    void move(char direction);
    void preview(int id) const;
    void print_status() const;
    void print_map() const;

private:
    int rows;
    int cols;
    char *cells;
    int clicker_count;
    Clicker *clickers;
    Joel joel;
    long long turn;
    GameState state;

    bool is_inside(Position p) const;
    char &cell(Position p);
    char cell(Position p) const;
    int find_alive_clicker(Position p) const;
    void move_clickers();
    int count_alive() const;
    string get_state_name() const;

    static void fight(Joel &joel, Clicker &clicker);
    static void simulate_fight(Joel joel, Clicker clicker);
    static int manhattan(Position a, Position b);
    static Position neighbor(Position p, char direction);
};

class Executer
{
public:
    Executer();
    Executer(const Executer &other) = delete;
    Executer &operator=(const Executer &other) = delete;
    ~Executer();

    void init();
    void run();

private:
    Game *game;
    Game *checkpoint;

    void save();
    void load();
};

Weapon::Weapon()
    : damage(20), capacity(8), ammo(8)
{
}

Weapon::Weapon(const string &name)
    : Weapon()
{
    if (name == "REVOLVER")
    {
        damage = 35;
        capacity = 4;
        ammo = 4;
    }
    else if (name == "SHOTGUN")
    {
        damage = 60;
        capacity = 2;
        ammo = 2;
    }
}

Weapon::Weapon(int damage, int capacity, int ammo)
    : damage(damage), capacity(capacity), ammo(ammo)
{
}

int Weapon::get_damage() const
{
    return damage;
}

int Weapon::get_ammo() const
{
    return ammo;
}

bool Weapon::has_ammo() const
{
    return ammo > 0;
}

void Weapon::consume_bullet()
{
    if (ammo > 0)
    {
        ammo--;
    }
}

void Weapon::add_ammo(int amount)
{
    ammo += amount;
    if (ammo > capacity)
    {
        ammo = capacity;
    }
}

Joel::Joel()
    : health(0), max_health(0), base_power(0)
{
}

Joel::Joel(int health, int base_power, const Weapon &weapon, Position position)
    : health(health),
      max_health(health),
      base_power(base_power),
      weapon(weapon),
      position(position)
{
}

int Joel::get_health() const
{
    return health;
}

int Joel::get_ammo() const
{
    return weapon.get_ammo();
}

Position Joel::get_position() const
{
    return position;
}

bool Joel::is_alive() const
{
    return health > 0;
}

int Joel::attack()
{
    if (weapon.has_ammo())
    {
        weapon.consume_bullet();
        return weapon.get_damage();
    }
    return base_power;
}

void Joel::take_damage(int damage)
{
    health -= damage;
    if (health < 0)
    {
        health = 0;
    }
}

void Joel::heal(int amount)
{
    health += amount;
    if (health > max_health)
    {
        health = max_health;
    }
}

void Joel::reload(int amount)
{
    weapon.add_ammo(amount);
}

void Joel::move_to(Position target)
{
    position = target;
}

Clicker::Clicker()
    : id(0), health(0), power(0)
{
}

Clicker::Clicker(int id, int health, int power, Position position)
    : id(id), health(health), power(power), position(position)
{
}

int Clicker::get_id() const
{
    return id;
}

int Clicker::get_health() const
{
    return health;
}

int Clicker::get_power() const
{
    return power;
}

Position Clicker::get_position() const
{
    return position;
}

bool Clicker::is_alive() const
{
    return health > 0;
}

void Clicker::take_damage(int damage)
{
    health -= damage;
    if (health < 0)
    {
        health = 0;
    }
}

void Clicker::move_to(Position target)
{
    position = target;
}

Game::Game(istream &in)
    : rows(0),
      cols(0),
      cells(nullptr),
      clicker_count(0),
      clickers(nullptr),
      turn(0),
      state(GameState::PLAYING)
{
    in >> rows >> cols;
    cells = new char[rows * cols];

    Position joel_start;
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            char symbol;
            in >> symbol;
            cells[r * cols + c] = symbol;

            if (symbol == 'C')
            {
                clicker_count++;
            }
            else if (symbol == 'J')
            {
                joel_start = {r, c};
                cells[r * cols + c] = '.';
            }
        }
    }

    int health;
    int base_power;
    string type;
    in >> health >> base_power >> type;

    Weapon weapon;
    if (type == "CUSTOM")
    {
        int damage;
        int capacity;
        int ammo;
        in >> damage >> capacity >> ammo;
        weapon = Weapon(damage, capacity, ammo);
    }
    else if (type != "DEFAULT")
    {
        weapon = Weapon(type);
    }
    joel = Joel(health, base_power, weapon, joel_start);

    clickers = new Clicker[clicker_count];
    int next = 0;
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            if (cells[r * cols + c] == 'C')
            {
                int clicker_health;
                int power;
                in >> clicker_health >> power;
                clickers[next] = Clicker(next + 1, clicker_health, power, {r, c});
                next++;
                cells[r * cols + c] = '.';
            }
        }
    }
}

Game::Game(const Game &other)
    : rows(other.rows),
      cols(other.cols),
      cells(new char[other.rows * other.cols]),
      clicker_count(other.clicker_count),
      clickers(new Clicker[other.clicker_count]),
      joel(other.joel),
      turn(other.turn),
      state(other.state)
{
    for (int i = 0; i < rows * cols; i++)
    {
        cells[i] = other.cells[i];
    }
    for (int i = 0; i < clicker_count; i++)
    {
        clickers[i] = other.clickers[i];
    }
}

Game::~Game()
{
    delete[] cells;
    delete[] clickers;
}

bool Game::is_inside(Position p) const
{
    return p.row >= 0 && p.row < rows && p.col >= 0 && p.col < cols;
}

char &Game::cell(Position p)
{
    return cells[p.row * cols + p.col];
}

char Game::cell(Position p) const
{
    return cells[p.row * cols + p.col];
}

int Game::find_alive_clicker(Position p) const
{
    for (int i = 0; i < clicker_count; i++)
    {
        Position q = clickers[i].get_position();
        if (clickers[i].is_alive() && q.row == p.row && q.col == p.col)
        {
            return i;
        }
    }
    return -1;
}

int Game::manhattan(Position a, Position b)
{
    return abs(a.row - b.row) + abs(a.col - b.col);
}

Position Game::neighbor(Position p, char direction)
{
    if (direction == 'U')
        p.row--;
    else if (direction == 'R')
        p.col++;
    else if (direction == 'D')
        p.row++;
    else
        p.col--;
    return p;
}

void Game::fight(Joel &joel, Clicker &clicker)
{
    while (joel.is_alive() && clicker.is_alive())
    {
        clicker.take_damage(joel.attack());
        if (clicker.is_alive())
        {
            joel.take_damage(clicker.get_power());
        }
    }
}

void Game::simulate_fight(Joel joel, Clicker clicker)
{
    fight(joel, clicker);
    cout << joel.get_health() << ' '
         << joel.get_ammo() << ' '
         << clicker.get_health() << '\n';
}

void Game::preview(int id) const
{
    simulate_fight(joel, clickers[id - 1]);
}

void Game::move(char direction)
{
    if (state != GameState::PLAYING)
    {
        return;
    }

    Position target = neighbor(joel.get_position(), direction);
    if (!is_inside(target) || cell(target) == '#')
    {
        return;
    }

    turn++;

    int enemy = find_alive_clicker(target);
    if (enemy != -1)
    {
        fight(joel, clickers[enemy]);
        if (!joel.is_alive())
        {
            state = GameState::DEAD;
            return;
        }
    }

    joel.move_to(target);

    if (cell(target) == 'E')
    {
        state = GameState::WON;
        return;
    }

    if (cell(target) == 'A')
    {
        joel.reload(2);
        cell(target) = '.';
    }
    else if (cell(target) == 'M')
    {
        joel.heal(25);
        cell(target) = '.';
    }

    move_clickers();
}

void Game::move_clickers()
{
    const string order = "URDL";

    for (int i = 0; i < clicker_count; i++)
    {
        if (!clickers[i].is_alive())
        {
            continue;
        }

        Position goal = joel.get_position();
        Position best = clickers[i].get_position();
        int best_distance = manhattan(best, goal);
        bool found = false;

        for (char direction : order)
        {
            Position next = neighbor(clickers[i].get_position(), direction);
            if (!is_inside(next) || cell(next) == '#' || cell(next) == 'E' ||
                find_alive_clicker(next) != -1)
            {
                continue;
            }

            int distance = manhattan(next, goal);
            if (distance < best_distance)
            {
                best_distance = distance;
                best = next;
                found = true;
            }
        }

        if (!found)
        {
            continue;
        }

        if (manhattan(best, goal) == 0)
        {
            fight(joel, clickers[i]);
            if (!joel.is_alive())
            {
                state = GameState::DEAD;
                return;
            }
        }
        else
        {
            clickers[i].move_to(best);
        }
    }
}

int Game::count_alive() const
{
    int alive = 0;
    for (int i = 0; i < clicker_count; i++)
    {
        if (clickers[i].is_alive())
        {
            alive++;
        }
    }
    return alive;
}

string Game::get_state_name() const
{
    if (state == GameState::PLAYING)
        return "PLAYING";
    if (state == GameState::WON)
        return "WON";
    return "DEAD";
}

void Game::print_status() const
{
    cout << turn << ' '
         << joel.get_position().row + 1 << ' '
         << joel.get_position().col + 1 << ' '
         << joel.get_health() << ' '
         << joel.get_ammo() << ' '
         << count_alive() << ' '
         << get_state_name() << '\n';
}

void Game::print_map() const
{
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            Position p = {r, c};
            char symbol = cell(p);

            if (joel.get_position().row == r && joel.get_position().col == c)
            {
                symbol = 'J';
            }
            else if (find_alive_clicker(p) != -1)
            {
                symbol = 'C';
            }
            cout << symbol;
        }
        cout << '\n';
    }
}

Executer::Executer()
    : game(nullptr), checkpoint(nullptr)
{
}

Executer::~Executer()
{
    delete game;
    delete checkpoint;
}

void Executer::init()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    game = new Game(cin);
}

void Executer::save()
{
    delete checkpoint;
    checkpoint = new Game(*game);
}

void Executer::load()
{
    if (checkpoint == nullptr)
    {
        return;
    }
    delete game;
    game = new Game(*checkpoint);
}

void Executer::run()
{
    int q;
    cin >> q;

    for (int i = 0; i < q; i++)
    {
        string command;
        cin >> command;

        if (command == "MOVE")
        {
            char direction;
            cin >> direction;
            game->move(direction);
        }
        else if (command == "SAVE")
        {
            save();
        }
        else if (command == "LOAD")
        {
            load();
        }
        else if (command == "PREVIEW")
        {
            int id;
            cin >> id;
            game->preview(id);
        }
        else if (command == "STATUS")
        {
            game->print_status();
        }
        else if (command == "MAP")
        {
            game->print_map();
        }
    }
}

int main()
{
    Executer executer;
    executer.init();
    executer.run();
    return 0;
}