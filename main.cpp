#include <iostream>
#include <cmath>
#include <stdexcept>

using namespace std;

// 1e18 < 2e60
int MAX_POWER_2 = 60;

string afterPowerOfTwo(const string &s, int power)
{
    int n = s.size();

    long long d = 1 % n;
    for (int j = 0; j < power; j++)
        d = (d * 2) % n;

    string res(n, '0');
    for (int i = 0; i < n; i++)
    {
        int l = i - (int)d;
        if (l < 0)
        {
            l += n;
        }
        int r = i + (int)d;
        if (r >= n)
        {
            r -= n;
        }
        res[i] = ((s[l] - '0') ^ (s[r] - '0')) + '0';
    }
    return res;
}

string show_light_status(string &status, unsigned long long int time)
{
    int i = 0;
    while (time > 0 && MAX_POWER_2 - i >= 0)
    {
        unsigned long long int power = pow(2, MAX_POWER_2 - i);
        i++;
        if (power > time)
        {
            continue;
        }
        time -= power;
        status = afterPowerOfTwo(status, MAX_POWER_2 - i + 1);
    }
    return status;
}

int main()
{
    // 3 < n < 2e5 => so int is enough
    unsigned int light_numbrs;
    cin >> light_numbrs;

    //  0 < k < 1e18 => we need long long int
    unsigned long long int passing_time;
    cin >> passing_time;
    string initial_lights_status;
    try
    {
        // it is better to use pointer to use lower memory
        cin >> initial_lights_status;
        // check the equality
        if (initial_lights_status.size() > light_numbrs)
        {
            throw invalid_argument("you provide insufficient light !");
        }
    }
    catch (const invalid_argument &e)
    {
        // cerr << e.what() << endl;
        return 0;
    }

    cout << show_light_status(initial_lights_status, passing_time) << endl;

    return 0;
}