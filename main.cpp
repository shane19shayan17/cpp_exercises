#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class GridSolver
{
    using Pixel = vector<vector<pair<unsigned long long int, bool>>>;
    using list = queue<pair<int, int>>;

public:
    GridSolver(int h, int w)
        : height_(h), width_(w)
    {
    }

    void show_pixels()
    {
        for (int i = 0; i < height_; i++)
        {
            for (int j = 0; j < width_; j++)
            {
                cout << pixels.at(i).at(j).first;
            }
            cout << endl;
        }
    }

    void get_input()
    {
        for (int i = 0; i < height_; i++)
        {
            vector<pair<unsigned long long int, bool>> w;
            w.resize(width_);
            for (int j = 0; j < width_; j++)
            {
                cin >> w.at(j).first;
                if (w.at(j).first >= MAX_VALUE_PER_CELL)
                {
                    list_.push({i, j});
                    w.at(j).second = true;
                }
                else
                {
                    w.at(j).second = false;
                }
            }
            pixels.push_back(w);
        }
    }

    void solve()
    {
        while (list_.size() > 0)
        {
            pair<int, int> pose = list_.front();
            list_.pop();

            // remove pixel from queue
            pair<unsigned long long int, bool> &pixel = pixels.at(pose.first).at(pose.second);
            pixel.second = false;

            // compute carry and mod
            unsigned long long int carry = pixel.first / MAX_VALUE_PER_CELL;
            pixel.first = pixel.first % MAX_VALUE_PER_CELL;

            update_neighboor_cell(carry, {pose.first + 1, pose.second});
            update_neighboor_cell(carry, {pose.first - 1, pose.second});
            update_neighboor_cell(carry, {pose.first, pose.second + 1});
            update_neighboor_cell(carry, {pose.first, pose.second - 1});
        }
    }

    void show_fallen()
    {
        cout << fallen << endl;
    }

private:
    short int height_, width_;
    unsigned long long int fallen = 0;
    Pixel pixels;
    list list_;

    short int MAX_VALUE_PER_CELL = 4;

    void update_neighboor_cell(unsigned long long int carry, pair<int, int> pose)
    {
        if (pose.first > height_ - 1 || pose.first < 0 || pose.second > width_ - 1 || pose.second < 0)
        {
            fallen += carry;
        }
        else
        {
            pixels.at(pose.first).at(pose.second).first += carry;
            if (pixels.at(pose.first).at(pose.second).first >= MAX_VALUE_PER_CELL &&
                !pixels.at(pose.first).at(pose.second).second)
            {
                list_.push(pose);
                pixels.at(pose.first).at(pose.second).second = true;
            }
        }
    }
};

int main()
{
    // 3 < n < 2e5 => so int is enough
    short int height, width;
    cin >> height >> width;

    GridSolver gs(height, width);

    // get grid from user
    gs.get_input();

    gs.solve();

    // show grid
    gs.show_pixels();
    // show fallen number
    gs.show_fallen();

    return 0;
}