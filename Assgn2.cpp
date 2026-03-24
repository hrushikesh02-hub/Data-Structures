#include <iostream>
#include <vector>
using namespace std;

class BST
{
public:
    string name;
    float cet_score;
    int student_id;
    int admission_status;
    BST *left;
    BST *right;
    static int cnt;

    void create();
    void insert(BST *root, BST *next);
    void Add();
    int TotalCount(BST *root);
    void Topper(BST *root);
    void FirstThreeToppers(BST *root);
    void AdmittedIIT(BST *root);
    void NotAdmittedIIT(BST *root);
    int Height(BST *root);
    void HighestLowest(BST *root);
    void display(BST *root);
    void searchStudent(BST *root, int id);
}*root;

int BST::cnt = 0;

void BST::create()
{
    root = new BST;
    root->name = "XYZ";
    root->cet_score = 90;
    root->student_id = 0;
    root->admission_status = 0;
    root->right = root->left = NULL;
}

void BST::Add()
{
    int x;
    do
    {
        BST *next = new BST;
        cout << "Enter Student ID : ";
        cin >> next->student_id;
        cout << "Enter Name : ";
        cin >> next->name;
        cout << "Enter CET score : ";
        cin >> next->cet_score;
        next->right = next->left = NULL;

        if (next->cet_score > 90)
        {
            next->admission_status = 1;
        }
        else
        {
            next->admission_status = 0;
        }

        insert(root, next);

        cout << "Do you want to insert more students ?(1/0) : ";
        cin >> x;
    } while (x == 1);
}

void BST::insert(BST *root, BST *next)
{
    if (next->cet_score < root->cet_score)
    {
        if (root->left == NULL)
            root->left = next;
        else
            insert(root->left, next);
    }
    else
    {
        if (root->right == NULL)
            root->right = next;
        else
            insert(root->right, next);
    }
}

int BST::TotalCount(BST *root)
{
    if (root == NULL)
        return 0;
    int leftcount = TotalCount(root->left);
    int rightcount = TotalCount(root->right);

    return leftcount + rightcount + 1;
}

void BST::display(BST *root)
{
    BST *temp = root;
    BST *st[100];
    int top = -1;

    while (temp != NULL || top != -1)
    {
        while (temp != NULL)
        {
            st[++top] = temp;
            temp = temp->left;
        }
        temp = st[top--];
        cout << "ID: " << temp->student_id << " Name: " << temp->name
             << " Score: " << temp->cet_score << endl;
        temp = temp->right;
    }
}

void BST::Topper(BST *root)
{
    if (root == NULL)
        return;

    if (root->right == NULL)
    {
        cout << "Topper Name: " << root->name << endl;
        cout << "Topper Score: " << root->cet_score << endl;
        return;
    }
    Topper(root->right);
}

int BST::Height(BST *root)
{
    if (root == NULL)
        return -1;
    int leftht = Height(root->left);
    int rightht = Height(root->right);

    return max(leftht, rightht) + 1;
}

void BST::HighestLowest(BST *root)
{
    if (root == NULL)
        return;

    BST *temp = root;

    while (temp->right != NULL)
        temp = temp->right;
    cout << "Highest Score: " << temp->cet_score << endl;
    cout << "Student Name: " << temp->name << endl;

    temp = root;
    while (temp->left != NULL)
        temp = temp->left;
    cout << "Lowest Score: " << temp->cet_score << endl;
    cout << "Student Name: " << temp->name << endl;
}

void BST::searchStudent(BST *root, int id)
{
    if (root == NULL)
        return;

    searchStudent(root->left, id);

    if (root->student_id == id)
    {
        cout << "Student Found!" << endl;
        cout << "Name: " << root->name << endl;
        cout << "CET Score: " << root->cet_score << endl;
        cout << "Admission Status: " << (root->admission_status == 1 ? "IIT" : "Non-IIT") << endl;
        return;
    }

    searchStudent(root->right, id);
}

void BST::FirstThreeToppers(BST *root)
{
    if (root == NULL || cnt == 3)
        return;

    FirstThreeToppers(root->right);

    if (cnt < 3)
    {
        cout << cnt + 1 << ". Name: " << root->name << endl;
        cout << "   CET Score: " << root->cet_score << endl;
        cnt++;
    }

    if (cnt < 3)
    {
        FirstThreeToppers(root->left);
    }
}

void BST::AdmittedIIT(BST *root)
{
    if (root == NULL)
        return;

    AdmittedIIT(root->left);
    if (root->admission_status == 1)
    {
        cout << "Name: " << root->name << endl;
        cout << "CET Score: " << root->cet_score << endl;
    }
    AdmittedIIT(root->right);
}

void BST::NotAdmittedIIT(BST *root)
{
    if (root == NULL)
        return;

    NotAdmittedIIT(root->left);
    if (root->admission_status == 0)
    {
        cout << "Name: " << root->name << endl;
        cout << "CET Score: " << root->cet_score << endl;
    }
    NotAdmittedIIT(root->right);
}

int main()
{
    BST s;
    int choice;
    int id;
    s.create();

    while (1)
    {
        cout << "\n------STUDENT INFO SYSTEM------" << endl;
        cout << "1. Add Student" << endl;
        cout << "2. Search Student" << endl;
        cout << "3. Display All Records" << endl;
        cout << "4. Display Total Count" << endl;
        cout << "5. Display Topper" << endl;
        cout << "6. Display First Three Toppers" << endl;
        cout << "7. Display Students Admitted in IIT" << endl;
        cout << "8. Display Students Admitted in NON-IIT" << endl;
        cout << "9. Display Height of the Tree" << endl;
        cout << "10. Display Highest and Lowest CET-Score" << endl;
        cout << "11. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            s.Add();
            break;
        case 2:
            cout << "Enter Student ID: ";
            cin >> id;
            s.searchStudent(root, id);
            break;
        case 3:
            s.display(root);
            break;
        case 4:
            cout << "Total Students: " << s.TotalCount(root) << endl;
            break;
        case 5:
            s.Topper(root);
            break;
        case 6:
            s.cnt = 0;
            s.FirstThreeToppers(root);
            break;
        case 7:
            cout << "Students Admitted to IIT:" << endl;
            s.AdmittedIIT(root);
            break;
        case 8:
            cout << "Students Admitted to NON-IIT:" << endl;
            s.NotAdmittedIIT(root);
            break;
        case 9:
            cout << "Height of Tree: " << s.Height(root) << endl;
            break;
        case 10:
            s.HighestLowest(root);
            break;
        case 11:
            cout << "Exiting Program..." << endl;
            return 0;
        default:
            cout << "Invalid choice! Try again." << endl;
        }
    }
    return 0;
}
