#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

struct Variable
{
    Variable(string n,long long int ad)
        : name(n), address(ad)
    {
        value = 0;
    }
    string name;
    long long int value;
    long long int address;
};

class Memory
{
public:
    ~Memory()
    {
        delete[] queries;
    }

    void setup()
    {
        set_variables();
        set_queries();
    }

    void print()
    {
        for (int i = 0; i < variable_size_; i++)
        {
            // cout << variables.at(i).name << ' ' << variables.at(i).value << endl;
            cout << "name : " << variables.at(i).name << " | value : " << variables.at(i).value << " | point to : " << variables.at(i).address << endl;
        }
    }

    void analyze()
    {
        for (int i = 0; i < query_size_; i++)
        {
            parse_query(*(queries + i));
            long long int right_assignment = get_right_assignment();

            int left_var_index = find_variable_index(left_variable);
            Variable left_var = variables.at(left_var_index);

            if (left_operator == "*")
            {
                int first_pointer = left_var.value;
                variables.at(first_pointer).value = right_assignment;
            }
            else if (left_operator == "**")
            {
                int first_pointer = left_var.value;
                int second_pointer = variables.at(first_pointer).value;
                variables.at(second_pointer).value = right_assignment;
            }
            else if (left_operator == "***")
            {
                int first_pointer = left_var.value;
                int second_pointer = variables.at(first_pointer).value;
                int third_pointer = variables.at(second_pointer).value;
                variables.at(third_pointer).value = right_assignment;
            }
            else
            {
                variables.at(left_var_index).value = right_assignment;
            }
        }
    }

private:
    string *queries;
    int variable_size_;
    int query_size_;

    string left_operator = "";
    string left_variable = "";
    string right_operator = "";
    string right_variable = "";

    vector<Variable> variables;

    // operators there are
    const vector<char> operators = {'*', '&'};

    void set_variables()
    {
        cin >> variable_size_;

        for (int i = 0; i < variable_size_; i++)
        {
            string var;
            cin >> var;
            variables.push_back({var, i});
        }
    }

    void set_queries()
    {
        cin >> query_size_;
        cin.ignore();

        queries = new string[query_size_];
        for (int i = 0; i < query_size_; i++)
        {
            getline(cin, *(queries + i));
        }
    }

    int find_variable_index(string name)
    {
        for (int i = 0; i < variable_size_; i++)
        {
            if (variables.at(i).name == name)
            {
                return i;
            }
        }
        return -1;
    }

    // findout left operators
    void findout_operator(char word, string &opr)
    {
        for (int j = 0; j < operators.size(); j++)
        {
            if (word == operators.at(j))
            {
                opr += word;
            }
        }
    }

    // findout left variable
    void findout_variable(char word, string &var)
    {
        if ((word >= 'A' && word <= 'Z') ||
            (word >= 'a' && word <= 'z') ||
            (word >= '0' && word <= '9') ||
            word == '_')
        {
            var += word;
        }
    }

    void parse_query(string query)
    {
        // reset parts
        left_operator = "";
        left_variable = "";
        right_operator = "";
        right_variable = "";

        int q_size = query.size();
        int right_query_index = 0;
        for (int i = 0; i < q_size; i++)
        {
            char word = query[i];

            // ignore space and =
            if (word == ' ' || word == '=')
            {
                right_query_index = i + 1;
                break;
            }

            // find left operator
            findout_operator(word, left_operator);
            // find left variable
            findout_variable(word, left_variable);
        }

        // right part of query
        for (int i = right_query_index; i < q_size; i++)
        {
            char word = query[i];

            // ignore space and =
            if (word == ' ' || word == '=')
            {
                continue;
            }

            // find left operator
            findout_operator(word, right_operator);
            // find left variable
            findout_variable(word, right_variable);
        }
    }

    long long int get_right_assignment()
    {
        int right_var_index = find_variable_index(right_variable);

        if (right_operator == "*")
        {
            int first_pointer = variables.at(right_var_index).value;
            return variables.at(first_pointer).value;
        }
        else if (right_operator == "**")
        {
            int first_pointer = variables.at(right_var_index).value;
            int second_pointer = variables.at(first_pointer).value;
            return variables.at(second_pointer).value;
        }
        else if (right_operator == "***")
        {
            int first_pointer = variables.at(right_var_index).value;
            int second_pointer = variables.at(first_pointer).value;
            int third_pointer = variables.at(second_pointer).value;
            return variables.at(third_pointer).value;
        }
        else if (right_operator == "&")
        {
            return variables.at(right_var_index).address;
        }
        else
        {
            // means that there are pure number
            if (right_var_index == -1)
            {
                return stoll(right_variable);
            }
            return variables.at(right_var_index).value;
        }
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