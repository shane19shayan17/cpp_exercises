#include <iostream>
#include <vector>
#include <memory>
#include <string>

using namespace std;

struct Leg
{
    Leg(long long t, bool shelter, int change)
        : temptation(t), has_shelter(shelter), change_request(change)
    {
    }

    long long temptation;
    bool has_shelter;
    int change_request;
};

class Companion
{
public:
    Companion(long long pain)
        : pain_threshold(pain), temptation(0)
    {
    }

    void set_temptation(const long long &p)
    {
        temptation = p;
    }

    long long get_temptation()
    {
        return temptation;
    }

    long long get_max_temptation()
    {
        return pain_threshold;
    }

private:
    const long long pain_threshold;
    long long temptation;
};

class Executer
{
public:
    void init()
    {
        cin >> companions_number >> legs_number >> owner;
        owner -= 1;

        for (int i = 0; i < companions_number; i++)
        {
            long long pain;
            cin >> pain;
            companions.push_back(make_shared<Companion>(pain));
        }

        for (int i = 0; i < legs_number; i++)
        {
            long long temptation;
            bool has_shelter;
            int change_request;
            cin >> temptation >> has_shelter >> change_request;
            legs.push_back(make_shared<Leg>(temptation, has_shelter, change_request));
        }
    }

    void run()
    {
        for (int i = 0; i < legs_number; i++)
        {
            traversed_legs++;
            navigate(i);

            last_owner = owner;

            change_owner(i);

            if (companions.at(owner)->get_temptation() >= companions.at(owner)->get_max_temptation())
            {
                result = "FAIL";
                break;
            }
        }
    }

    void show_output()
    {
        printf("%s %d %d\n", result.c_str(), traversed_legs, owner + 1);

        for (int i = 0; i < companions_number; i++)
        {
            cout << companions.at(i)->get_temptation() << ' ';
        }
        cout << endl;
    }

private:
    vector<shared_ptr<Companion>> companions;
    vector<shared_ptr<Leg>> legs;

    int companions_number;
    int legs_number;
    int owner;
    int last_owner;
    string result = "SUCCESS";
    int traversed_legs = 0;

    void navigate(int leg_n)
    {
        companions.at(owner)->set_temptation(companions.at(owner)->get_temptation() + legs.at(leg_n)->temptation);
    }

    void change_owner(int leg_n)
    {
        int next_owner = legs.at(leg_n)->change_request;
        if (next_owner == 0 || !legs.at(leg_n)->has_shelter)
        {
            return;
        }

        shared_ptr<Companion> candidate = companions.at(next_owner - 1);
        if (candidate->get_temptation() >= candidate->get_max_temptation()) 
        {
            return;
        }

        owner = next_owner - 1;
    }
};

int main()
{
    shared_ptr<Executer> executer = make_shared<Executer>();
    executer->init();
    executer->run();
    executer->show_output();
}