#include<iostream>
#include<vector>
using namespace std;

class Sports
{
private:
    string sport_name;
    double fees;

public:
    Sports():sport_name(""),fees(0){}

    Sports(string sn,double f):sport_name(sn),fees(f){}

    void display()
    {
        cout<<"Sport Name : "<<sport_name<<endl;
        cout<<"Fees : "<<fees<<endl;
    }

    void accept()
    {
        cout<<"Sport Name : ";
        cin>>sport_name;
        cout<<"Fees : ";
        cin>>fees;
    }

    string getSportName()
    {
        return sport_name;
    }
};

class Person
{
private:
    int age;

protected:
    string name;

public:
    Person():name(""),age(0){}

    Person(string n,int a):name(n),age(a){}

    virtual void accept()
    {
        cout<<"Name : ";
        cin>>name;
        cout<<"Age : ";
        cin>>age;
    }

    virtual void display()
    {
        cout<<"Name : "<<name<<endl;
        cout<<"Age : "<<age<<endl;
    }

    virtual ~Person(){}
};

class Player : public Person
{
private:
    int id;
    int mobile;
    vector<Sports*> sports_list;

public:
    Player():Person(),id(0),mobile(0){}

    Player(string name,int age,int id,int mobile)
        :Person(name,age),id(id),mobile(mobile){}

    void accept()
    {
        Person::accept();
        cout<<"Id : ";
        cin>>id;
        cout<<"Mobile : ";
        cin>>mobile;
    }

    void display()
    {      
        Person::display();
        cout<<"Id : "<<id<<endl;
        cout<<"Mobile : "<<mobile<<endl;
        cout<<"Sports List : "<<endl;
        for(Sports* s : sports_list)
        {
            s->display();
            cout<<endl;
        }
    }

    int getId()
    {
        return id;
    }

    string getName()
    {
        return name;
    }

    void addSports(Sports *s)
    {
        sports_list.push_back(s);
    }

    void getSportsList()
    {
        cout<<"------Sports List------"<<endl;
        for(Sports* s : sports_list)
        {
            s->display();
            cout<<endl;
        }
    }
};

int menuList()
{
    int choice;

    cout<<"\n----- MENU -----"<<endl;
    cout<<"0. Exit"<<endl; 
    cout<<"1. Add new player"<<endl;
    cout<<"2. Add new sport"<<endl;
    cout<<"3. Enroll player into sport"<<endl;
    cout<<"4. Show player's sports"<<endl;
    cout<<"5. Display all players"<<endl;
    cout<<"Enter choice : ";
    cin>>choice;

    return choice;
}

void addNewSports(vector<Sports*> &sports_list)
{
    Sports *s = new Sports();
    s->accept();
    sports_list.push_back(s);
}

void enrollPlayer(vector<Player*> &player_list, vector<Sports*> &sports_list)
{
    int id;
    cout<<"Enter Player Id : ";
    cin>>id;

    bool found=false;

    for(Player* p : player_list)
    {
        if(id == p->getId())
        {
            found=true;

            cout<<"Available Sports"<<endl;

            for(Sports* s : sports_list)
                s->display();

            cout<<"Enter sport name : ";
            string name;
            cin>>name;

            for(Sports* s : sports_list)
            {
                if(name == s->getSportName())
                {
                    p->addSports(s);
                    cout<<"Sport added successfully"<<endl;
                }
            }
        }
    }

    if(!found)
        cout<<"Invalid Player ID"<<endl;
}

void displayPlayerSports(vector<Player*> &player_list)
{
    cout<<"Enter Player Name : ";
    string name;
    cin>>name;

    bool found=false;

    for(Player* p : player_list)
    {
        if(name == p->getName())
        {
            found=true;
            p->getSportsList();
        }
    }

    if(!found)
        cout<<"Invalid Name"<<endl;
}

int main()
{
    int choice;

    vector<Player*> player_list;
    vector<Sports*> sports_list;

    while((choice = menuList()) != 0)
    {
        switch(choice)
        {
        case 1:
        {
            Player *p = new Player();
            p->accept();
            player_list.push_back(p);
            break;
        }

        case 2:
            addNewSports(sports_list);
            break;

        case 3:
            enrollPlayer(player_list,sports_list);
            break;

        case 4:
            displayPlayerSports(player_list);
            break;

        case 5:
        {
            cout<<"--- All Players ---"<<endl;
            for(Player* p : player_list)
            {
                p->display();
                cout<<endl;
            }
            break;
        }
        }
    }

    // Memory cleanup
    for(Player* p : player_list)
        delete p;

    for(Sports* s : sports_list)
        delete s;

    return 0;
}