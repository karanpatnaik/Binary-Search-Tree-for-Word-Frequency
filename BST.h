 #include <iostream>
 #include <sstream>
 #include <string> 
 #include <chrono> 
 #include <fstream>
 #include <cctype>
 
using namespace std;
class BST{

    public:
        struct Node {
            string word;
            int frequency;
            Node* leftChild;
            Node* rightChild;
            Node (string newWord){
                word = newWord;
                frequency = 1;
                leftChild = nullptr;
                rightChild = nullptr;
            }
        };
        BST();
        ~BST();
        void insert(string s);
        void remove(string s);
        void deleteTree(Node* node);
        Node* getSmallestNode(Node* parent, Node* current);
        void display();
        void display(Node* node);
        string sanitizeWord(string s);
        Node* search(string s, int& depth);
        int getTraversalCount();
        
    private: 

        Node* root;
        int traversalCount;
        string representation;
};

