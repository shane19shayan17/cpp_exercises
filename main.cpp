#include <iostream>
#include <vector>
#include <memory>
#include <string>

using namespace std;

class Warrior
{
public:
    Warrior(short int id, short int health, short int power)
        : ID(id), health_(health), power_(power), alive_("ALIVE")
    {
    }

    void get_status()
    {
        cout << ID << " " << health_ << " " << alive_ << endl;
    }

    bool is_alive()
    {
        if (alive_ == "ALIVE")
        {
            return true;
        }
        return false;
    }

    virtual short int get_power()
    {
        return power_;
    }

    virtual void under_attack(shared_ptr<Warrior> w) {}
    virtual void do_attack() {}

protected:
    short int ID;
    short int health_;
    short int power_;
    string alive_;

    void check_health()
    {
        if (health_ < 0)
        {
            alive_ = "DEFEATED";
            health_ = 0;
        }
    }
};

class Knight : public Warrior
{
public:
    Knight(short int id, short int health, short int power, short int armor)
        : Warrior(id, health, power), armor_(armor)
    {
    }

    void under_attack(shared_ptr<Warrior> w) override
    {
        if (alive_ != "ALIVE" || !w->is_alive())
        {
            return;
        }
        w->do_attack();
        short int remain_power = w->get_power() - armor_;
        if (remain_power > 0)
        {
            health_ -= remain_power;
        }

        check_health();
    }

private:
    short int armor_;
};

class Mage : public Warrior
{
public:
    Mage(short int id, short int health, short int power, short int mana)
        : Warrior(id, health, power), mana_(mana)
    {
    }

    short int get_power() override
    {
        if (mana_ >= 10)
        {
            mana_ -= 10;
            return power_ * 2;
        }
        return power_;
    }

    void under_attack(shared_ptr<Warrior> w) override
    {
        if (alive_ != "ALIVE" || !w->is_alive())
        {
            return;
        }
        w->do_attack();

        health_ -= w->get_power();

        check_health();
    }

private:
    short int mana_;
};

class Archer : public Warrior
{
public:
    Archer(short int id, short int health, short int power)
        : Warrior(id, health, power), attack_counter(0)
    {
    }

    short int get_power() override
    {
        if (attack_counter % 3 == 0)
        {
            return power_ * 2;
        }
        return power_;
    }

    void do_attack() override
    {
        attack_counter += 1;
    }

    void under_attack(shared_ptr<Warrior> w) override
    {
        if (alive_ != "ALIVE" || !w->is_alive())
        {
            return;
        }
        w->do_attack();

        health_ -= w->get_power();

        check_health();
    }

private:
    short int attack_counter;
};

class Arena
{
public:
    Arena(short int n_warrior)
        : n_warriors(n_warrior)
    {
    }

    void init_warriors()
    {
        string input;
        vector<string> parsed_input;
        for (int i = 0; i < n_warriors; i++)
        {
            getline(cin, input);
            parse_input(input, parsed_input);

            make_warrior(parsed_input);

            parsed_input.clear();
        }
    }

    void init_commands()
    {
        cin >> n_commands;
        cin.ignore();

        string input;
        vector<string> parsed_input;
        for (int i = 0; i < n_commands; i++)
        {
            getline(cin, input);

            parse_input(input, parsed_input);

            commands.push_back(parsed_input);

            parsed_input.clear();
        }
    }

    void do_commands()
    {
        for (int i = 0; i < commands.size(); i++)
        {
            auto input = commands.at(i);
            string command = input.at(0);
            short int first = stoi(input.at(1)) - 1;
            if (command == "ATTACK")
            {
                short int second = stoi(input.at(2)) - 1;
                warriors.at(second)->under_attack(warriors.at(first));
            }
            else if (command == "STATUS")
            {
                warriors.at(first)->get_status();
            }
        }
    }

private:
    vector<shared_ptr<Warrior>> warriors;
    vector<vector<string>> commands;

    short int n_warriors;
    short int n_commands;

    void parse_input(string s, vector<string> &parsed_input)
    {
        string p = "";
        for (int i = 0; i < s.size(); i++)
        {
            if (s[i] == ' ')
            {
                parsed_input.push_back(p);
                p = "";
                continue;
            }
            p += s[i];
        }
        parsed_input.push_back(p);
    }

    void make_warrior(const vector<string> &input)
    {

        string name = input.at(0);
        short int id = stoi(input.at(1));
        short int health = stoi(input.at(2));
        short int power = stoi(input.at(3));

        if (name == "Knight")
        {
            short int armor = stoi(input.at(4));
            auto knight = make_shared<Knight>(id, health, power, armor);
            warriors.push_back(knight);
        }
        else if (name == "Archer")
        {
            auto archer = make_shared<Archer>(id, health, power);
            warriors.push_back(archer);
        }
        else if (name == "Mage")
        {
            short int mana = stoi(input.at(4));
            auto mage = make_shared<Mage>(id, health, power, mana);
            warriors.push_back(mage);
        }
    }
};

int main()
{
    short int warrior_numbers;
    cin >> warrior_numbers;
    cin.ignore();

    auto arena = make_shared<Arena>(warrior_numbers);
    arena->init_warriors();
    arena->init_commands();
    arena->do_commands();
}