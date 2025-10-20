#include "main.h"

int main (int argc, char * argvp[]){
    try{
        if(argc < 2){
            throw logic_error("Not enough command-line arguments.");
        }
        std::ifstream inputFile(argvp[1]);
        if(!inputFile){
            throw invalid_argument("Unable to open file " + std::string(argvp[1])); 
        }
        auto startinsert = std::chrono::high_resolution_clock::now(); 
        BST tree;
        string toInsert; 
        while(inputFile >> toInsert){
            tree.insert(toInsert);
        }
        auto endinsert = std::chrono::high_resolution_clock::now();
        auto durationinsert = std::chrono::duration_cast<std::chrono::nanoseconds>(endinsert-startinsert);
        cout << "Time taken to insert words: " << durationinsert.count() << " nanoseconds" << endl;
        cout << "Traversal count during insertion: " << tree.getTraversalCount() << endl;
        // first user input to search for a word
        cout << "If you would like to look up a word, enter the word now (or enter nothing to skip): ";
        if(cin.peek() != '\n'){
            string wordToSearch;
            getline(cin, wordToSearch);
            int depth = 0; 
            BST::Node* foundNode = tree.search(wordToSearch, depth);
            if(foundNode != nullptr){
                cout << "Word '" << foundNode->word << "' found with frequency " << foundNode->frequency << endl;
                cout << "Depth of node: " << depth;
            }else{
                cout << "Word '" << wordToSearch << "' not found in BST."; 
            }
        }     
        cin.ignore(); // clear newline character from input buffer
        // second user input to remove a word
        cout<< "If you would like to delete a word, enter the word now (or enter nothing to skip): " << endl; 
        if(cin.peek() != '\n'){
            string wordToRemove;
            getline(cin, wordToRemove);
            tree.remove(wordToRemove);
            cout << wordToRemove << " has been removed from the BST (if it existed)." << endl;
        }
        // ask if the user wants to display the tree
        cin.ignore(); // clear newline character from input buffer
        cout << "If you would like to view the BST structure, enter ‘yes’ now (or enter nothing to skip): ";
        if(cin.peek() != '\n'){
            string displayChoice;
            getline(cin, displayChoice);
            if(displayChoice == "yes"){
                cout << "BST structure: " << endl;
                cout << "https://mshang.ca/syntree/" << endl;
                tree.display();
                cout << endl;
            }
        }

    
    }catch (const exception& e){
        cerr << "Error: " << e.what() << endl;
    }
    return 0;
}