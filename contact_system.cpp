/*
Develop a program that allows users to store and manage contact information. 
The program should provide options to add a new contact by entering their name, 
phone number, and email address. It should also allow users to view their contact list, 
edit existing contacts, and delete contacts if needed. 
The program should store the contacts in memory or in a file for persistent storage.
*/

#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class Contact
{
public:
    string name;
    string phone;
    string email;
};

vector<Contact> contacts;
void loadContacts()
{
    contacts.clear();
    ifstream file("contacts.txt");

    Contact c;
    while (file >> c.name >> c.phone >> c.email)
    {
        contacts.push_back(c);
    }

    file.close();
}

// Save contacts to file
void saveContacts()
{
    ofstream file("contacts.txt");

    for (int i = 0; i < contacts.size(); i++)
    {
        file << contacts[i].name << " "
             << contacts[i].phone << " "
             << contacts[i].email << endl;
    }

    file.close();
}

// Add Contact
void addContact()
{
    Contact c;

    cout << "\nEnter Name: ";
    cin >> c.name;

    cout << "Enter Phone Number: ";
    cin >> c.phone;

    cout << "Enter Email: ";
    cin >> c.email;

    contacts.push_back(c);
    saveContacts();

    cout << "\nContact Added Successfully!\n";
}

// View Contacts
void viewContacts()
{
    if (contacts.empty())
    {
        cout << "\nNo Contacts Found!\n";
        return;
    }

    cout << "\n----- Contact List -----\n";

    for (int i = 0; i < contacts.size(); i++)
    {
        cout << "\nContact " << i + 1 << endl;
        cout << "Name  : " << contacts[i].name << endl;
        cout << "Phone : " << contacts[i].phone << endl;
        cout << "Email : " << contacts[i].email << endl;
    }
}

// Edit Contact
void editContact()
{
    int index;

    viewContacts();

    if (contacts.empty())
        return;

    cout << "\nEnter Contact Number to Edit: ";
    cin >> index;

    if (index < 1 || index > contacts.size())
    {
        cout << "Invalid Contact Number!\n";
        return;
    }

    index--;

    cout << "Enter New Name: ";
    cin >> contacts[index].name;

    cout << "Enter New Phone: ";
    cin >> contacts[index].phone;

    cout << "Enter New Email: ";
    cin >> contacts[index].email;

    saveContacts();

    cout << "\nContact Updated Successfully!\n";
}

// Delete Contact
void deleteContact()
{
    int index;

    viewContacts();

    if (contacts.empty())
        return;

    cout << "\nEnter Contact Number to Delete: ";
    cin >> index;

    if (index < 1 || index > contacts.size())
    {
        cout << "Invalid Contact Number!\n";
        return;
    }

    contacts.erase(contacts.begin() + index - 1);

    saveContacts();

    cout << "\nContact Deleted Successfully!\n";
}

int main()
{
    int choice;

    loadContacts();

    do
    {
        cout << "\n===== Contact Management System =====\n";
        cout << "1. Add Contact\n";
        cout << "2. View Contacts\n";
        cout << "3. Edit Contact\n";
        cout << "4. Delete Contact\n";
        cout << "5. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addContact();
            break;

        case 2:
            viewContacts();
            break;

        case 3:
            editContact();
            break;

        case 4:
            deleteContact();
            break;

        case 5:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}