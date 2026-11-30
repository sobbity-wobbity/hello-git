#include <bits/stdc++.h>

// i want to represent each person as a struct with debts and credits
// i will use a hasmap of debts and credit owed

class BalanceSheet
{
    std::vector<Person> balance;
};

class Person
{
    std::string name;
    std::unordered_map<std::string,int> balance;
    //if name,money exists in balance then + represents name owes 
    //us cost otherwise - means we owe name cost.

    Person(std::string name)
    {
        this->name = name;
    }
};

int main()
{
    
}