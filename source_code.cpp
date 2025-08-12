"""TEXT EDITOR APPLICATION SOURCE CODE"""
  
#include <iostream>
#include <string>
using namespace std;

struct Node {
    char data;
    Node* next;
    Node* prev;
    Node(char ch) {
        data = ch;
        next = prev = nullptr;
    }
};

class TextEditor {
private:
    Node* head;
    Node* tail;

public:
    TextEditor() {
        head = tail = nullptr;
    }

    // Insert text at the end
    void insertText(string text) {
        for (char ch : text) {
            Node* newNode = new Node(ch);
            if (!head) {
                head = tail = newNode;
            } else {
                tail->next = newNode;
                newNode->prev = tail;
                tail = newNode;
            }
        }
        cout << "Text inserted successfully!\n";
    }

    // Delete text from position with length
    void deleteText(int pos, int len) {
        if (!head) {
            cout << "Text buffer is empty!\n";
            return;
        }

        Node* temp = head;
        int index = 1;

        // move to starting position
        while (temp && index < pos) {
            temp = temp->next;
            index++;
        }

        if (!temp) {
            cout << "Invalid position!\n";
            return;
        }

        // delete len nodes
        for (int i = 0; i < len && temp; i++) {
            Node* delNode = temp;
            temp = temp->next;

            if (delNode->prev) delNode->prev->next = delNode->next;
            else head = delNode->next; // deleting first node

            if (delNode->next) delNode->next->prev = delNode->prev;
            else tail = delNode->prev; // deleting last node

            delete delNode;
        }
        cout << "Text deleted successfully!\n";
    }

    // Display text
    void displayText() {
        if (!head) {
            cout << "Text buffer is empty!\n";
            return;
        }
        Node* temp = head;
        cout << "Text: ";
        while (temp) {
            cout << temp->data;
            temp = temp->next;
        }
        cout << "\n";
    }

    // Search text
    void searchText(string pattern) {
        if (!head) {
            cout << "Text buffer is empty!\n";
            return;
        }

        Node* temp = head;
        string buffer = "";
        while (temp) {
            buffer += temp->data;
            temp = temp->next;
        }

        if (buffer.find(pattern) != string::npos)
            cout << "Pattern found!\n";
        else
            cout << "Pattern not found!\n";
    }

    // Print in reverse
    void printReverse() {
        if (!tail) {
            cout << "Text buffer is empty!\n";
            return;
        }
        Node* temp = tail;
        cout << "Reversed Text: ";
        while (temp) {
            cout << temp->data;
            temp = temp->prev;
        }
        cout << "\n";
    }
};

int main() {
    TextEditor editor;
    int choice;

    do {
        cout << "\n--- Simple Text Editor ---\n";
        cout << "1. Insert Text\n";
        cout << "2. Delete Text\n";
        cout << "3. Display Text\n";
        cout << "4. Search Text\n";
        cout << "5. Print Reverse\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        cin.ignore(); // clear buffer

        switch (choice) {
            case 1: {
                string text;
                cout << "Enter text to insert: ";
                getline(cin, text);
                editor.insertText(text);
                break;
            }
            case 2: {
                int pos, len;
                cout << "Enter position to delete from (1-based): ";
                cin >> pos;
                cout << "Enter number of characters to delete: ";
                cin >> len;
                editor.deleteText(pos, len);
                break;
            }
            case 3:
                editor.displayText();
                break;
            case 4: {
                string word;
                cout << "Enter text to search: ";
                getline(cin, word);
                editor.searchText(word);
                break;
            }
            case 5:
                editor.printReverse();
                break;
            case 6:
                cout << "Exiting editor...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 6);

    return 0;
}
