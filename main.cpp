#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>

using namespace std;

struct Variable
{
    string name;
    long long int value;
    long long int address;
};

class Memory
{
public:
    void setup()
    {
        cin >> variable_size_;
        variables.resize(variable_size_);

        for (int i = 0; i < variable_size_; i++)
        {
            string var;
            cin >> var;
            variables.at(i) = {var, 0, i + 1};
            name_index[var] = i;
        }

        cin >> query_size_;
        cin.ignore();
    }

    void print()
    {
        for (int i = 0; i < variable_size_; i++)
        {
            cout << variables.at(i).name << ' ' << variables.at(i).value << endl;
            // cout << "name : " << variables.at(i).name << " | value : " << variables.at(i).value << " | point to : " << variables.at(i).address << endl;
        }
    }

    void analyze()
    {
        for (int i = 0; i < query_size_; i++)
        {
            string query;
            getline(cin, query);
            parse_query(query);
        }
    }

private:
    unordered_map<string, int> name_index;

    int variable_size_;
    int query_size_;

    vector<Variable> variables;

    // operators there are
    const vector<char> operators = {'*', '&'};

    int find_variable_index(const string &name)
    {
        auto it = name_index.find(name);
        if (it != name_index.end())
        {
            return it->second;
        }
        return -1;
    }

    long long int get_right_assignment(const string &op, const string &var_name)
    {
        if (op.empty())
        {
            int idx = find_variable_index(var_name);
            // pure number without any operator
            if (idx == -1)
            {
                return stoll(var_name);
            }
            return variables[idx].value;
        }

        int idx = find_variable_index(var_name);
        long long current_addr = variables[idx].value;

        // for n * we should go back as (n-1) address
        for (size_t k = 0; k < op.length() - 1; k++)
        {
            current_addr = variables[current_addr - 1].value;
        }

        return variables[current_addr - 1].value;
    }

    bool is_operator(char c)
    {
        for (int i = 0; i < operators.size(); i++)
        {
            if (c == operators.at(i))
            {
                return true;
            }
        }
        return false;
    }

    void assign_left_variable(const string left_operator, int left_var_index, long long int right_assignment)
    {
        Variable left_var = variables.at(left_var_index);

        if (left_operator.empty())
        {
            variables.at(left_var_index).value = right_assignment;
        }
        else
        {
            long long current_addr = left_var.value;

            for (size_t k = 0; k < left_operator.length() - 1; k++)
            {
                current_addr = variables.at(current_addr - 1).value;
            }

            if (current_addr > 0 && current_addr <= variable_size_)
            {
                variables.at(current_addr - 1).value = right_assignment;
            }
        }
    }

    void parse_query(string query)
    {
        // parse to 3 main part
        stringstream ss(query);
        string left_side, eq, right_side;
        ss >> left_side >> eq >> right_side;

        // Separate operator and variable name for left side
        string left_operator = "", left_variable = "";
        for (char c : left_side)
        {
            if (is_operator(c))
            {
                left_operator += c;
            }
            else
            {
                left_variable += c;
            }
        }

        string right_operator = "", right_variable = "";
        for (char c : right_side)
        {
            if (is_operator(c))
            {
                right_operator += c;
            }
            else
            {
                right_variable += c;
            }
        }

        long long int right_assignment = 0;
        if (right_operator == "&")
        {
            int right_var_index = find_variable_index(right_variable);
            right_assignment = variables.at(right_var_index).address;
        }
        else
        {
            right_assignment = get_right_assignment(right_operator, right_variable);
        }

        int left_var_index = find_variable_index(left_variable);
        assign_left_variable(left_operator, left_var_index, right_assignment);
    }
};

int main()
{

    Memory memory;
    memory.setup();
    memory.analyze();
    memory.print();

    // int a = 123;
    // int *b = &a;
    // *b = 345;
    // cout << a << endl;

    return 0;
}