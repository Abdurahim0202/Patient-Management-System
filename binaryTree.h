//Header File Binary Search Tree
#ifndef H_binaryTree
#define H_binaryTree

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

//Definition of the Node
template <class elemType>
struct nodeType
{
    elemType info;
    nodeType<elemType>* lLink;
    nodeType<elemType>* rLink;
};

struct Patient 
{
    int id;
    string firstName, lastName; 
    int age;
    int roomNumber;
    string diagnosis; 
    vector<string> medications;
    int admissionDay;     
    int admissionMonth;   
    int admissionYear;

    // Needed so BST can compare items
    bool operator>(const Patient& other) const {
        return id > other.id;
    }

    bool operator==(const Patient& other) const {
        return id == other.id;
    }
};
//Definition of the class
template <class elemType>
class binaryTreeType
{
public:
    const binaryTreeType<elemType>& operator=
        (const binaryTreeType<elemType>&);
    //Overload the assignment operator.

    bool isEmpty() const;
    //Function to determine whether the binary tree is empty.
    //Postcondition: Returns true if the binary tree is empty;
    //               otherwise, returns false.

    void inorderTraversal() const;
    //Function to do an inorder traversal of the binary tree.
    //Postcondition: Nodes are printed in inorder sequence.

    void preorderTraversal() const;
    //Function to do a preorder traversal of the binary tree.
    //Postcondition: Nodes are printed in preorder sequence.

    void postorderTraversal() const;
    //Function to do a postorder traversal of the binary tree.
    //Postcondition: Nodes are printed in postorder sequence.

    int treeHeight() const;
    //Function to determine the height of a binary tree.
    //Postcondition: Returns the height of the binary tree.

    int treeNodeCount() const;
    //Function to determine the number of nodes in a 
    //binary tree.
    //Postcondition: Returns the number of nodes in the 
    //               binary tree.

    int treeLeavesCount() const;
    //Function to determine the number of leaves in a 
    //binary tree.
    //Postcondition: Returns the number of leaves in the 
    //               binary tree.

    void destroyTree();
    //Function to destroy the binary tree.
    //Postcondition: Memory space occupied by each node 
    //               is deallocated.
    //               root = nullptr;

    virtual bool search(const elemType& searchItem) const = 0;
    //Function to determine if searchItem is in the binary 
    //tree.
    //Postcondition: Returns true if searchItem is found in 
    //               the binary tree; otherwise, returns 
    //               false.

    virtual void insert(const elemType& insertItem) = 0;
    //Function to insert insertItem in the binary tree.
    //Postcondition: If there is no node in the binary tree
    //               that has the same info as insertItem, a
    //               node with the info insertItem is created
    //               and inserted in the binary search tree.

    virtual void deleteNode(const elemType& deleteItem) = 0;
    //Function to delete deleteItem from the binary tree 
    //Postcondition: If a node with the same info as 
    //               deleteItem is found, it is deleted from
    //               the binary tree.
    //               If the binary tree is empty or 
    //               deleteItem is not in the binary tree, 
    //               an appropriate message is printed.

    binaryTreeType(const binaryTreeType<elemType>& otherTree);
    //Copy constructor

    binaryTreeType();
    //Default constructor

    void printPatients();
    void searchById(int id) const;
    void searchByName(string name) const; 
    void searchBySurname(string surnamename) const;
    void changePatient(int id);
    void printRoom(int room) const;
    void printByDiagnosis(string diagnosis) const;
    void saveToFile(string filename) const;
    void addMedication(int id); 
    void manageMedications(int id);
    void printNode(nodeType<elemType>* p); 

    ~binaryTreeType();
    //Destructor

protected:
    nodeType<elemType>* root;

private:

    void printPatients(nodeType<elemType>* p);
    void printRoom(nodeType<elemType>* p, int room, int& counter) const;
    void printByDiagnosis(nodeType<elemType>* p, string diagnosis, int& counter) const;
    bool searchById(nodeType<elemType>* p, int id) const;
    void changePatient(nodeType<elemType>* p, int id, bool& found);
    bool searchByName(nodeType<elemType>* p, string name) const;
    bool searchBySurname(nodeType<elemType>* p, string surname) const;
    void saveToFile(nodeType<elemType>* p, ofstream& out) const;
    void addMedication(nodeType<elemType>* p, int id, bool& found); 
    void manageMedications(nodeType<elemType>* p, int id, bool& found);

    void copyTree(nodeType<elemType>*& copiedTreeRoot,
        nodeType<elemType>* otherTreeRoot);
    //Makes a copy of the binary tree to which 
    //otherTreeRoot points. 
    //Postcondition: The pointer copiedTreeRoot points to
    //               the root of the copied binary tree.

    void destroy(nodeType<elemType>*& p);
    //Function to destroy the binary tree to which p points. 
    //Postcondition: Memory space occupied by each node, in 
    //               the binary tree to which p points, is 
    //               deallocated.
    //               p = nullptr;

    void inorder(nodeType<elemType>* p) const;
    //Function to do an inorder traversal of the binary
    //tree to which p points.  
    //Postcondition: Nodes of the binary tree, to which p
    //               points, are printed in inorder sequence.

    void preorder(nodeType<elemType>* p) const;
    //Function to do a preorder traversal of the binary
    //tree to which p points.  
    //Postcondition: Nodes of the binary tree, to which p
    //               points, are printed in preorder 
    //               sequence.

    void postorder(nodeType<elemType>* p) const;
    //Function to do a postorder traversal of the binary
    //tree to which p points.  
    //Postcondition: Nodes of the binary tree, to which p
    //               points, are printed in postorder 
    //               sequence.

    int height(nodeType<elemType>* p) const;
    //Function to determine the height of the binary tree
    //to which p points. 
    //Postcondition: Height of the binary tree to which 
    //               p points is returned.

    int max(int x, int y) const;
    //Function to determine the larger of x and y.
    //Postcondition: Returns the larger of x and y.

    int nodeCount(nodeType<elemType>* p) const;
    //Function to determine the number of nodes in 
    //the binary tree to which p points. 
    //Postcondition: The number of nodes in the binary 
    //               tree to which p points is returned.

    int leavesCount(nodeType<elemType>* p) const;
    //Function to determine the number of leaves in  
    //the binary tree to which p points 
    //Postcondition: The number of leaves in the binary 
    //               tree to which p points is returned.
};

//Definition of member functions

template <class elemType>
binaryTreeType<elemType>::binaryTreeType()
{
    root = nullptr;
}

template <class elemType>
bool binaryTreeType<elemType>::isEmpty() const
{
    return (root == nullptr);
}

template <class elemType>
void binaryTreeType<elemType>::inorderTraversal() const
{
    inorder(root);
}

//template <class elemType>
//void binaryTreeType<elemType>::printPatients() const
//{
//    cout << "Cutomer #1:" << endl; 
//    cout << "First Name: "; 
//    cout << this.
//}
template <class elemType>
void binaryTreeType<elemType>::preorderTraversal() const
{
    preorder(root);
}

template <class elemType>
void binaryTreeType<elemType>::postorderTraversal() const
{
    postorder(root);
}

template <class elemType>
int binaryTreeType<elemType>::treeHeight() const
{
    return height(root);
}

template <class elemType>
int binaryTreeType<elemType>::treeNodeCount() const
{
    return nodeCount(root);
}

template <class elemType>
int binaryTreeType<elemType>::treeLeavesCount() const
{
    return leavesCount(root);
}

template <class elemType>
void  binaryTreeType<elemType>::copyTree
(nodeType<elemType>*& copiedTreeRoot,
    nodeType<elemType>* otherTreeRoot)
{
    if (otherTreeRoot == nullptr)
        copiedTreeRoot = nullptr;
    else
    {
        copiedTreeRoot = new nodeType<elemType>;
        copiedTreeRoot->info = otherTreeRoot->info;
        copyTree(copiedTreeRoot->lLink, otherTreeRoot->lLink);
        copyTree(copiedTreeRoot->rLink, otherTreeRoot->rLink);
    }
} //end copyTree

void printPatientInfo(Patient& p)
{
    cout << "ID: " << p.id << endl;
    cout << "First Name: " << p.firstName << endl;
    cout << "Last Name: " << p.lastName << endl;
    cout << "Age: " << p.age << endl;
    cout << "Room Number: " << p.roomNumber << endl;
    cout << "Diagnosis: " << p.diagnosis << endl;

    cout << "Admission Date: "
        << p.admissionDay << "/"
        << p.admissionMonth << "/"
        << p.admissionYear << endl;

    cout << "Medications: ";
    if (p.medications.size() == 0) {
        cout << "No medications added to this patient yet. " << endl;
    }
    else {
        for (int i = 0; i < p.medications.size(); i++) {
            cout << p.medications[i] << ", ";
        }
        cout << endl;
    }

    cout << "------------------------------\n\n";
}


template <class elemType>
void binaryTreeType<elemType>::changePatient(int id)
{   
    bool found = false;
    changePatient(root, id, found);

    if (!found)
        cout << "*** No patient found with ID " << id << " ***\n" << endl; 
}
template <class elemType>
void binaryTreeType<elemType>::changePatient(nodeType<elemType>* p, int id, bool& found)
{
    if (p == nullptr || found == true)
        return;
    
    changePatient(p->lLink, id, found);
    if (found) return;

    if (p->info.id == id)
    {
        found = true; 

        cout << "Patient found. What would you like to update?\n";
        cout << "1. First Name\n";
        cout << "2. Last Name\n";
        cout << "3. Age\n";
        cout << "4. Room Number\n";
        cout << "5. Diagnosis\n";
        cout << "Enter your choice: ";

        int choice;
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter new first name: ";
            cin >> p->info.firstName; 
            break;

        case 2:
            cout << "Enter new last name: ";
            cin >> p->info.lastName;
            break;

        case 3:
            cout << "Enter new age: ";
            cin >> p->info.age;
            break;

        case 4:
            cout << "Enter new room number: ";
            cin >> p->info.roomNumber;
            break;

        case 5:
            cout << "Enter new diagnosis: ";
            cin >> p->info.diagnosis;
            break;

        default:
            cout << "Invalid choice.\n";
        }
        cout << endl;
        cout << "***Patient information updated successfully.***\n";
        cout << endl; 
        return;
    }

    changePatient(p->rLink, id, found);
}

template <class elemType>
void binaryTreeType<elemType>::addMedication(int id)
{
    bool found = false;
    addMedication(root, id, found);

    if (!found)
        cout << "*** No patient found with ID " << id << " ***\n\n";
}

template <class elemType>
void binaryTreeType<elemType>::addMedication(nodeType<elemType>* p, int id, bool& found)
{
    if (p == nullptr || found)
        return;

    addMedication(p->lLink, id, found);
    if (found) return;

    if (p->info.id == id)
    {
        found = true;
        cin.ignore();
        while (true)
        {
            string med;
            cout << "Enter medication name (or type 'Done' to stop): ";
            getline(cin, med);

            if (med == "Done")
                break;

            p->info.medications.push_back(med);
            cout << "*** Medication added ***\n";
        }

        cout << "\n*** All medications added successfully ***\n\n";
        return;
    }

    addMedication(p->rLink, id, found);
}
template <class elemType>
void binaryTreeType<elemType>::manageMedications(int id)
{
    bool found = false;
    manageMedications(root, id, found);

    if (!found)
        cout << "*** No patient found with ID " << id << " ***\n\n";
}

void deleteMedication(Patient& p)
{
    if (p.medications.empty())
    {
        cout << "*** No medications to delete. ***\n\n";
        return;
    }

    cout << "Medications:\n";
    for (int i = 0; i < p.medications.size(); i++)
        cout << i + 1 << ". " << p.medications[i] << "\n";

    cout << "\nEnter the number to delete: ";
    int num;
    cin >> num;

    if (num < 1 || num > p.medications.size())
    {
        cout << "Invalid selection.\n\n";
        return;
    }

    p.medications.erase(p.medications.begin() + (num - 1));
    cout << "*** Medication deleted successfully ***\n\n";
}

void editMedication(Patient& p)
{
    if (p.medications.empty())
    {
        cout << "*** No medications to edit. ***\n\n";
        return;
    }

    cout << "Medications:\n";
    for (int i = 0; i < p.medications.size(); i++)
        cout << i + 1 << ". " << p.medications[i] << "\n";

    cout << "\nEnter the number to edit: ";
    int num;
    cin >> num;

    if (num < 1 || num > p.medications.size())
    {
        cout << "Invalid selection.\n";
        return;
    }

    cin.ignore();

    cout << "Enter new medication name: ";
    string newMed;
    getline(cin, newMed);

    p.medications[num - 1] = newMed;

    cout << "*** Medication updated successfully ***\n\n";
}


template <class elemType>
void binaryTreeType<elemType>::manageMedications(nodeType<elemType>* p, int id, bool& found)
{
    if (p == nullptr || found)
        return;

    manageMedications(p->lLink, id, found);
    if (found) return;

    if (p->info.id == id)
    {
        found = true;

        cout << "\nPatient found:\n";
        cout << p->info.firstName << " " << p->info.lastName << endl;
        cout << "Diagnosis: " << p->info.diagnosis << endl;
        cout << "Medications: " << p->info.medications.size() << "\n\n";

        cout << "What would you like to do?\n";
        cout << "1. Add medication\n";
        cout << "2. Delete medication\n";
        cout << "3. Change medication\n";
        cout << "Enter choice: ";

        int choice;
        cin >> choice;

        switch (choice)
        {
        case 1:
            addMedication(id); 
            break;

        case 2:
            deleteMedication(p->info);
            break;

        case 3:
            editMedication(p->info);
            break;

        default:
            cout << "Invalid choice.\n";
        }

        return;
    }

    manageMedications(p->rLink, id, found);
}
template <class elemType>
void binaryTreeType<elemType>::printPatients()
{
    printPatients(root);
}

template <class elemType>
void binaryTreeType<elemType>::printPatients(nodeType<elemType>* p)
{
    if (p != nullptr)
    {
        printPatients(p->lLink);
        printPatientInfo(p->info);
        printPatients(p->rLink);
    }
}

template <class elemType>
void binaryTreeType<elemType>::printRoom(int room) const
{
    int counter = 0;
    printRoom(root, room, counter);

    if (counter == 0)
        cout << endl << "*** No patients found in the room '" << room << "' ***\n";
    else
        cout << "*** Total patients in the room '" << room << "': "
        << counter << " ***\n" << endl;
}

template <class elemType>
void binaryTreeType<elemType>::printRoom(nodeType<elemType>* p, int room, int& counter) const
{
    if (p == nullptr)
        return;


    printRoom(p->lLink, room, counter);

    if (p->info.roomNumber == room)  
    {
        printPatientInfo(p->info); 
        counter++; 
    }

    printRoom(p->rLink, room, counter);
}

template <class elemType>
void binaryTreeType<elemType>::printByDiagnosis(string diagnosis) const
{
    int counter = 0;

    printByDiagnosis(root, diagnosis, counter);

    if (counter == 0)
        cout << endl << "*** No patients with the diagnosis '" << diagnosis << "' ***\n";
    else
        cout << endl << "*** Total patients with diagnosis '" << diagnosis << "': "
        << counter << " ***\n" << endl;
}

template <class elemType>
void binaryTreeType<elemType>::printByDiagnosis(nodeType<elemType>* p, string diagnosis, int& counter) const
{
    if (p == nullptr)
        return;

    printByDiagnosis(p->lLink, diagnosis, counter);

    if (p->info.diagnosis == diagnosis)
    {
        printPatientInfo(p->info); 
        counter++;
    }

    printByDiagnosis(p->rLink, diagnosis, counter);
}

template <class elemType>
void binaryTreeType<elemType>::searchById(int id) const
{
    if (!searchById(root, id))
    {
        cout << endl<< "***No patient found with ID " << id << " ***" << ".\n";
    }
}

template <class elemType>
bool binaryTreeType<elemType>::searchById(nodeType<elemType>* p, int id) const
{
    if (p == nullptr)
        return false;

    if (p->info.id == id)
    {
        cout << "Information about the patient with ID: " << id << "\n";
        printPatientInfo(p->info);
        return true;
    }
    if (searchById(p->lLink, id))
        return true;

    return searchById(p->rLink, id);
}

template <class elemType>
void binaryTreeType<elemType>::searchByName(string name) const
{
    if (!searchByName(root, name))
    {
        cout <<endl<< "***No patient found with first name " << name <<  "***"".\n";
    }
}

template <class elemType>
bool binaryTreeType<elemType>::searchByName(nodeType<elemType>* p, string name) const
{
    if (p == nullptr)
        return false;

    if (p->info.firstName == name)
    {
        cout << "Information about the patient with First Name: " << name << "\n";
        printPatientInfo(p->info);
        return true;
    }

    return searchByName(p->lLink, name) || searchByName(p->rLink, name);
}

template <class elemType>
void binaryTreeType<elemType>::searchBySurname(string surname) const
{
    if (!searchBySurname(root, surname))
    {
        cout << endl <<  "*** No patient found with last name " << surname << "***"".\n";
    }
}

template <class elemType>
bool binaryTreeType<elemType>::searchBySurname(nodeType<elemType>* p, string surname) const
{
    if (p == nullptr)
        return false;

    if (p->info.lastName == surname)
    {
        cout << "Information about the patient with Last Name: " << surname << "\n";
        cout << "-------------------------\n";
        printPatientInfo(p->info);
        return true;
    }
    return searchBySurname(p->lLink, surname) || searchBySurname(p->rLink, surname);
}
template <class elemType>
void binaryTreeType<elemType>::saveToFile(string filename) const
{
    ofstream out(filename);

    if (!out)
    {
        cout << "Error opening file: " << filename << endl;
        return;
    }

    saveToFile(root, out);

    out.close();
    cout << endl << "*** Data successfully saved to: " << filename << " ***" << << endl<< endl;
}

template <class elemType>
void binaryTreeType<elemType>::saveToFile(nodeType<elemType>* p, ofstream& out) const
{
    if (p == nullptr)
        return;

    saveToFile(p->lLink, out);

    out << "-------------------------\n";
    out << "ID: " << p->info.id << "\n";
    out << "First Name: " << p->info.firstName << "\n";
    out << "Last Name: " << p->info.lastName << "\n";
    out << "Age: " << p->info.age << "\n";
    out << "Room Number: " << p->info.roomNumber << "\n";
    out << "Diagnosis: " << p->info.diagnosis << "\n";
    out << "Medications: ";
    if (p->info.medications.size() == 0) {
        out << "No medications added to this patient yet. " << endl;
    }
    else {
        for (int i = 0; i < p->info.medications.size(); i++) {
            out << p->info.medications[i] << ", ";
        }
        out << endl;
    } 
    out << "Admission Date: " << p->info.admissionMonth << "/" << p->info.admissionDay << "/" << p->info.admissionYear << endl; 

    saveToFile(p->rLink, out);
}
template <class elemType>
void binaryTreeType<elemType>::preorder
(nodeType<elemType>* p) const
{
    if (p != nullptr)
    {
        cout << p->info << " ";
        preorder(p->lLink);
        preorder(p->rLink);
    }
}


template <class elemType>
void binaryTreeType<elemType>::postorder(nodeType<elemType>* p) const
{
    if (p != nullptr)
    {
        postorder(p->lLink);
        postorder(p->rLink);
        cout << p->info << " ";
    }
}

template <class elemType>
const binaryTreeType<elemType>& binaryTreeType<elemType>::operator=(const binaryTreeType<elemType>& otherTree)
{
    if (this != &otherTree)
    {
        if (root != nullptr)   //if the binary tree is not empty,
            //destroy the binary tree
            destroy(root);

        if (otherTree.root == nullptr) //otherTree is empty
            root = nullptr;
        else
            copyTree(root, otherTree.root);
    }//end else

    return *this;
}

template <class elemType>
void  binaryTreeType<elemType>::destroy(nodeType<elemType>*& p)
{
    if (p != nullptr)
    {
        destroy(p->lLink);
        destroy(p->rLink);
        delete p;
        p = nullptr;
    }
}

template <class elemType>
void  binaryTreeType<elemType>::destroyTree()
{
    destroy(root);
}

//copy constructor
template <class elemType>
binaryTreeType<elemType>::binaryTreeType(const binaryTreeType<elemType>& otherTree)
{
    if (otherTree.root == nullptr) //otherTree is empty
        root = nullptr;
    else
        copyTree(root, otherTree.root);
}

//Destructor
template <class elemType>
binaryTreeType<elemType>::~binaryTreeType()
{
    destroy(root);
}

template<class elemType>
int binaryTreeType<elemType>::height(nodeType<elemType>* p) const
{
    if (p == nullptr)
        return 0;
    else
        return 1 + max(height(p->lLink), height(p->rLink));
}

template <class elemType>
int binaryTreeType<elemType>::max(int x, int y) const
{
    if (x >= y)
        return x;
    else
        return y;
}

template<class elemType>
int binaryTreeType<elemType>::nodeCount(nodeType<elemType>* p) const
{
    if (p == nullptr)
        return 0;
    else
        return 1 + nodeCount(p->lLink) + nodeCount(p->rLink);
}

template<class elemType>
int binaryTreeType<elemType>::leavesCount(nodeType<elemType>* p) const
{
    if (p == nullptr)
        return 0;
    else
        if (p->lLink == nullptr && p->rLink == nullptr)
            return 1;
        else
            return leavesCount(p->lLink) + leavesCount(p->rLink);
}

#endif

#pragma once
