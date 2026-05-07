#include<iostream>
#include<fstream>
#include<string>
#include<cmath>
#include<iomanip>
using namespace std;

class MPN//A class of a row of data
{
public:
    string triplet;
    int INDEX;
    int Lower;
    int Upper;
};

class Triplet//A class of triplet
{
public:
    int first;//The first integer of triplet
    int second;//The second integer of triplet
    int third;//The third integer of triplet
    int all;//Combine them to form a three figure
};
//Create some functions
void List(MPN m[]);
int Search(MPN m[]);
void Insert(MPN m[]);
void Update(MPN m[]);
void Query(MPN m[]);
void Exit(MPN m[]);

int globalCount = 0;//Count the number of data

int main()
{
    MPN m[216];
    char choice;
    ifstream mpn;
    mpn.open("MPN_table.txt");//Open the file
    while (!mpn)
    {
        cout << "The file can't be opened!!" << endl;
        break;
    }

    for (int i = 0; i < 17; i++)
    {
        mpn >> m[i].triplet >> m[i].INDEX >> m[i].Lower >> m[i].Upper;//Input all data
        globalCount++;
        if (m[i].INDEX == 0)//To prevent overload
        {
            break;
        }
    }
    mpn.close();
    cout << "    Menu" << endl;//Choose one function
    cout << "(a) List" << endl;
    cout << "(b) Search" << endl;
    cout << "(c) Insert" << endl;
    cout << "(d) Update" << endl;
    cout << "(e) Query" << endl;
    cout << "(f) Exit" << endl;

    do
    {
        cin >> choice;
        switch (choice)//Open the menu
        {
        case 'a': List(m); break;
        case 'b': Search(m); break;
        case 'c': Insert(m); break;
        case 'd': Update(m); break;
        case 'e': Query(m); break;
        case 'f': Exit(m); break;
        }
    } while (choice != 'f');
    return 0;
}

void List(MPN m[])//List all data
{
    cout << "MPN\t\t" << "Index/100 ml\t\t\t" << "Lower\t\t\t" << "Upper" << endl;
    for (int i = 0; i < globalCount; i++)
    {
        cout << m[i].triplet << "\t\t\t" << m[i].INDEX << "\t\t\t" << m[i].Lower << "\t\t\t" << m[i].Upper << endl;//Output all the data
    }
    cout<<"Choose another function"<<endl;
}
int Search(MPN m[])//Search a specific row of data
{
    string check;
    cout << "Enter a triplet:" << endl;//Enter which one you want to search
    cin >> check;
    for (int i = 0; i < globalCount; i++)
    {
        if (check == m[i].triplet)
        {
            cout << "For triplet " << check << ",MPN=" << m[i].INDEX << ";95% of samples contain between " << m[i].Lower << " and\t" << m[i].Upper << " bacterial/ml";//Search!!
            return i;
        }
    }
    cout<<"Choose another function"<<endl;
}
void Insert(MPN m[])
{
    Triplet T[216];
    char ch;
    cout << "Enter the data(terminated by -1):" << endl;//"Insert those data
    do
    {
        globalCount++;
        cout << "Enter the triplet:" << endl;
        cin >> m[globalCount - 1].triplet;
        cout << "Enter the INDEX:" << endl;
        cin >> m[globalCount - 1].INDEX;
        cout << "Enter the Lower:" << endl;
        cin >> m[globalCount - 1].Lower;
        cout << "Enter the Upper:" << endl;
        cin >> m[globalCount - 1].Upper;

    for (int i = 0; i < globalCount; i++)//transform triplets into 3-digits integers
    {
        T[i].first = m[i].triplet[0] - '0';
        T[i].second = m[i].triplet[2] - '0';
        T[i].third = m[i].triplet[4] - '0';
        T[i].all = 100 * T[i].first + 10 * T[i].second + T[i].third;
    }
    for (int w = 0; w<globalCount ; w++)//Compare integers and rearrange them
    {
        if (T[w].all > T[globalCount-1].all)
            swap(m[w], m[globalCount-1]);
    }
    cout << "Do you want to continue?(Y/N):" << endl;
    cin >> ch;
    }while(ch!='N');
    cout<<"Choose another function"<<endl;
}

void Update(MPN m[])//Update the Lower and Upper
{
    int change1, change2, target;
    target = Search(m);//Find the data to be updated
    cout << endl;
    cout << "Update the data:" << endl;
    cout << "Lower=";
    cin >> change1;
    cout<<"Upper=";
    cin>>change2;
    m[target].Lower = change1;//Update the lower and upper data
    m[target].Upper = change2;
    cout << "The updated lower is" << m[target].Lower << ",the updated upper is" << m[target].Upper << endl;
    cout<<"Choose another function"<<endl;
}
void Query(MPN m[])//Search and select some data that fit your requirements
{
    int tube;
    double mlgroup;
    Triplet T[216];
    for (int i = 0; i < globalCount; i++)//Transform a triplet into three figures
    {
        T[i].first = m[i].triplet[0] - '0';
        T[i].second = m[i].triplet[2] - '0';
        T[i].third = m[i].triplet[4] - '0';
    }
    cout << "Enter the data :";//Enter a integer of the triplet
    cout << "Group(10/1/0.1):" << endl;//Decide which group for your number
    cin >> mlgroup;
    if (mlgroup == 0.1)
    {
        cout << "tube:";
        cin >> tube;
        for (int k = 0; k < globalCount; k++)
        {
            if (T[k].third == tube)
            {
                cout << "Combination of Positives\t" << "MPN Index/100ml\t\t\t" << "Lower\t\t\t" << "Upper" << endl;
                cout << m[k].triplet << "\t\t\t\t" << m[k].INDEX << "\t\t\t\t" << m[k].Lower << "\t\t\t" << m[k].Upper << endl;
            }
        }
    }
    else if (mlgroup == 1)
    {
        cout << "tube:";
        cin >> tube;
        for (int k = 0; k < globalCount; k++)
        {
            if (T[k].second == tube)
            {
                cout << "Combination of Positives\t" << "MPN Index/100ml\t\t\t" << "Lower\t\t\t" << "Upper" << endl;
                cout << m[k].triplet << "\t\t\t\t" << m[k].INDEX << "\t\t\t\t" << m[k].Lower << "\t\t\t" << m[k].Upper << endl;
            }
        }
    }
    else if (mlgroup == 10)
    {
        cout << "tube:";
        cin >> tube;
        for (int k = 0; k < globalCount; k++)
        {
            if (T[k].first == tube)
            {
                cout << "Combination of Positives\t" << "MPN Index/100ml\t\t\t" << "Lower\t\t\t" << "Upper" << endl;
                cout << m[k].triplet << "\t\t\t\t" << m[k].INDEX << "\t\t\t\t" << m[k].Lower << "\t\t\t" << m[k].Upper << endl;
            }
        }
    }
    cout<<"Choose another function"<<endl;
}
void Exit(MPN m[])//Exit this program and reserve all data
{
    ofstream MPNout;
    MPNout.open("MPN_table.txt");
    for (int i = 0; i < globalCount; i++)
    {
        MPNout << m[i].triplet << "\t\t" << m[i].INDEX << "\t\t" << m[i].Lower << "\t\t" << m[i].Upper << endl;
    }
    cout << "Ok!" << endl;
}

