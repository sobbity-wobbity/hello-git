#include <bits/stdc++.h>

// i want to represent each person as a struct with debts and credits
// i will use a hasmap of debts and credit owed

int g_id = 0;

class Person
{
    public:

    int id;
    std::string name;
    std::unordered_map<std::string,int> balance;
    int total_debt;                                 //this is a negative number
    int total_credit; 

    //if name,money exists in balance then + represents name owes 
    //us cost otherwise - means we owe name cost.

    Person()
    {
        id = -1;
        total_debt = 0;
        total_credit = 0;
    }

    Person(std::string name)
    {
        this->name = name;
        id = g_id++;
        total_credit = 0;
        total_debt = 0;
    }

    void addRecord(const std::string& name, int cost)
    {
        if (name == this->name) return;
        int prev = balance[name];

        if (prev<0) total_debt-=prev;
        else total_credit-=prev;
        
        int next = prev+cost;
        if (next==0) balance.erase(name);
        else
        {
            balance[name] = next;
            if (next>0) total_credit+=next;
            else total_debt+=next;
        }
    }

};

class BalanceSheet
{
    public:

    std::unordered_map<int,Person> balance_sheet;
    std::unordered_map<std::string,int> name_id_map;

    BalanceSheet() = default;
    BalanceSheet(const std::vector<std::string>& names)
    {
        for (const std::string& name: names)
            addPerson(name);
    }

    void addPerson(const std::string& name)
    {
        if (name_id_map.find(name)!=name_id_map.end()) return;
        Person p(name);
        name_id_map[name] = p.id;
        balance_sheet[p.id] = p;
    }

    void splitExpenseEven(const std::string& paid_by, const std::vector<std::string>& split_among, int cost)
    {

        addPerson(paid_by);
        for (const std::string& person_name : split_among) {
            addPerson(person_name);
        }

        Person& payer = balance_sheet[name_id_map[paid_by]];

        int size = (int)split_among.size();
        if (size<=0)
        {
            std::cout<<"please enter valid list"<<std::endl;
            return;
        }
        
        int a; int b;
        a = cost%size;
        b = size - a; // b people get (cost-a)/size and the rest get that +1;

        for (int i=0; i<a; i++)
        {
            Person& p = balance_sheet[name_id_map[split_among[i]]];
            p.addRecord(paid_by,-(cost/size +1));
            payer.addRecord(split_among[i],cost/size+1);
        }
        for (int i=a; i<a+b; i++)
        {
            Person& p = balance_sheet[name_id_map[split_among[i]]];
            p.addRecord(paid_by,-cost/size);
            payer.addRecord(split_among[i],cost/size);
        }
    }

    void printBalanceSheet()
    {
        for (const auto& [id, p] : balance_sheet) {
            std::cout << p.name << " (Credit: " << p.total_credit
                      << ", Debt: " << p.total_debt << ")\n";
            for (const auto& [other, amt] : p.balance) {
                if (amt > 0)
                    std::cout << "  " << other << " owes " << p.name << ": " << amt << "\n";
                else
                    std::cout << "  " << p.name << " owes " << other << ": " << -amt << "\n";
            }
        }
    }

};

void expenseCycle(BalanceSheet& bs)
{
    std::cout<<"Who payed?: ";
    std::string payer; 
    std::getline(std::cin,payer);
    
    std::cout<<"Whats the Amount?: ";
    std::string amount; int amt;
    std::getline(std::cin,amount);

    std::stringstream ss_amt(amount);
    if (!(ss_amt>>amt) || amt<=0) 
    {
        std::cout<<"Invalid amount"<<std::endl;
        return;
    }

    std::cout<<"Split among?: ";
    std::string namelist;
    std::getline(std::cin,namelist);

    std::stringstream ss_name(namelist);
    std::vector<std::string> split_among;
    std::string names;

    while (ss_name>>names) split_among.push_back(names);

    if (payer.empty() || split_among.empty())
    {
        std::cout<<"Plz enter a payer and/or list of people"<<std::endl;
        return;
    }
    bs.splitExpenseEven(payer,split_among,amt);
}

int main()
{
    /*
    std::vector<std::string> test = {"Alice","Bob","Charlie"};
    BalanceSheet bs(test);
    bs.splitExpenseEven("Alice",{"helloe"},100);
    bs.printBalanceSheet();
    return 0;
    */
    BalanceSheet bs;
    while (true)
    {
        std::cout << "\n1) Add expense\n2) Show balances\n3) Quit\n> ";
        std::string choice;
        if (!std::getline(std::cin, choice)) break;   // stops on end of input

        if (choice == "1") expenseCycle(bs);
        else if (choice == "2") bs.printBalanceSheet();
        else if (choice == "3") break;
        else std::cout << "Unknown option\n";
    }
    return 0;


}