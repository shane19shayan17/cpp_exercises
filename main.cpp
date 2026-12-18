#include <iostream>
#include <memory>

using namespace std;

class Sortland
{
public:
    Sortland(short int row, short int column)
        : n_row(row), n_column(column)
    {
        map = new int *[n_row];
        for (int i = 0; i < n_row; i++)
        {
            map[i] = new int[n_column];
        }
    }

    ~Sortland()
    {
        for (int i = 0; i < n_row; i++)
        {
            delete[] map[i];
        }

        delete[] map;
        delete[] test_cases;
    }

    void get_grid()
    {
        for (int i = 0; i < n_row; i++)
        {
            for (int j = 0; j < n_column; j++)
            {
                cin >> map[i][j];
            }
        }
    }

    void get_test_cases()
    {
        cin >> test_cases_number;

        test_cases = new int[test_cases_number];
        for (int i = 0; i < test_cases_number; i++)
        {
            cin >> test_cases[i];
        }
    }

    bool find_number(int num)
    {
        bool find = false;

        short int r = n_row - 1;
        short int c = 0;

        while (inplace(r, c))
        {
            int map_num = map[r][c];
            if (map_num == num)
            {
                find = true;
                break;
            }

            else if (map_num > num)
            {
                r -= 1;
            }
            else // (map_num < num)
            {
                c += 1;
            }
        }

        return find;
    }

    void print_answers()
    {
        for (int i = 0; i < test_cases_number; i++)
        {
            if (find_number(test_cases[i]))
            {
                cout << 'y' << endl;
            }
            else
            {
                cout << 'n' << endl;
            }
        }
    }

private:
    short int n_row;
    short int n_column;

    int **map;
    short int test_cases_number;
    int *test_cases;

    bool inplace(short int r, short int c)
    {
        return (r >= 0 && r < n_row) && (c >= 0 && c < n_column);
    }
};

int main()
{
    short int row_numbers, column_numbers;
    cin >> row_numbers >> column_numbers;

    auto sortland = make_shared<Sortland>(row_numbers, column_numbers);
    sortland->get_grid();
    sortland->get_test_cases();
    sortland->print_answers();

    return 0;
}