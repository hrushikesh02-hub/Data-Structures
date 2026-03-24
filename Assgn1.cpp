#include <iostream>
using namespace std;

class FamilyTree
{
public:
    string name, education;
    int age, aadharno;
    FamilyTree *left;
    FamilyTree *right;

    void create();
    void insert(FamilyTree *root, FamilyTree *next);
    void AddMore();
    void display(FamilyTree *root);
    bool search(FamilyTree *root, int target);
    bool printAncestors(FamilyTree *root, string name);
    void currentGeneration(FamilyTree *root, int height, int level);
    void showSiblings(FamilyTree *root);
    int height(FamilyTree *root);

} *root;

void FamilyTree ::create()
{
    root = new FamilyTree;
    cout << "Enter Name : ";
    cin >> root->name;
    cout << "Enter Education : ";
    cin >> root->education;
    cout << "Enter Age : ";
    cin >> root->age;
    cout << "Enter Aadhar Number : ";
    cin >> root->aadharno;
    root->left = root->right = NULL;
}

void FamilyTree ::AddMore()
{
    FamilyTree *next;
    next = new FamilyTree;
    cout << "Enter Name : ";
    cin >> next->name;
    cout << "Enter Education : ";
    cin >> next->education;
    cout << "Enter Age : ";
    cin >> next->age;
    cout << "Enter Aadhar Number : ";
    cin >> next->aadharno;
    next->left = next->right = NULL;

    insert(root, next);
}
void FamilyTree ::insert(FamilyTree *root, FamilyTree *next)
{
    char x;
    cout << "On which side of " << root->name << " do you want to add " << next->name << "(L/R) ? : ";
    cin >> x;

    if (x == 'L' || x == 'l')
    {
        if (root->left == NULL)
            root->left = next;
        else
            insert(root->left, next);
    }
    else if (x == 'R' || x == 'r')
    {
        if (root->right == NULL)
            root->right = next;
        else
            insert(root->right, next);
    }
}

void FamilyTree ::display(FamilyTree *root)
{
    if (root == NULL)
        return;

    cout << root->name << "\t" << root->education << "\t" << root->age << "\t" << root->aadharno << endl;
    display(root->left);
    display(root->right);
}

bool FamilyTree ::search(FamilyTree *root, int target)
{
    if (root == NULL)
        return false;

    if (root->aadharno == target)
        return true;

    return search(root->left, target) || search(root->right, target);
}



void FamilyTree ::currentGeneration(FamilyTree *root, int height, int level)
{
    if (root == NULL)
        return;

    if (height == level)
        cout << root->name << "\t" << root->education << "\t" << root->age << "\t" << root->aadharno << endl;

    currentGeneration(root->left, height, level + 1);
    currentGeneration(root->right, height, level + 1);
}

void FamilyTree ::showSiblings(FamilyTree *root)
{
    if (root == NULL)
        return;

    if (root->left && root->right)
    {
        cout << root->left->name << endl;
        cout << root->right->name << endl;
    }

    showSiblings(root->left);
    showSiblings(root->right);
}

int FamilyTree ::height(FamilyTree *root)
{
    if (root == NULL)
        return 0;

    int leftht = height(root->left);
    int rightht = height(root->right);

    return max(leftht, rightht) + 1;
}

int main()
{
    FamilyTree f;
    int choice, target, h;
    string name;

    do
    {
        cout << "\n----- FAMILY TREE MENU -----" << endl;
        cout << "1. Create Family Tree" << endl;
        cout << "2. Insert New Member" << endl;
        cout << "3. Display Family Tree" << endl;
        cout << "4. Search Record" << endl;
        cout << "5. Print Ancestors" << endl;
        cout << "6. Show Current Generation" << endl;
        cout << "7. Show Siblings" << endl;
        cout << "8. Number of Generations" << endl;
        cout << "9. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            f.create();
            break;

        case 2:
            f.AddMore();
            break;

        case 3:
            cout << "Name" << "\t" << "Education" << "\t" << "Age" << "\t" << "Aadhar Number" << endl;
            f.display(root);
            break;

        case 4:
            cout << "Enter Aadhar number to search: ";
            cin >> target;
            if (f.search(root, target))
                cout << "Record Found\n";
            else
                cout << "Record Not Found\n";
            break;

        case 5:
            cout << "Enter name to print ancestors: ";
            cin >> name;
            cout << "Ancestors are : ";
            f.printAncestors(root, name);
            break;

        case 6:
            h = f.height(root);
            cout << "Current Generation Members:\n";
            f.currentGeneration(root, h, 1);
            break;

        case 7:
            cout << "Siblings in the family tree:\n";
            f.showSiblings(root);
            break;

        case 8:
            cout << "Number of Generations : " << f.height(root) << endl;
            break;

        case 9:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 9);
}