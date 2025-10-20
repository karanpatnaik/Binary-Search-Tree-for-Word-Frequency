    #include "BST.h"

    BST::BST() {
        root = nullptr;
        traversalCount = 0;
    }   
    BST::~BST() {
        deleteTree(root);
    }   
    void BST::deleteTree(BST::Node* node) {
        if (node != nullptr) {
            deleteTree(node->leftChild);
            deleteTree(node->rightChild);
            delete node;
        }
        node = nullptr;
    }
    void BST::insert(string s) {
        s = sanitizeWord(s);
        if(root == nullptr) {
            root = new Node(s);
            return;
        }
        Node* current = root;
        traversalCount++;

        while(true) {
            if(s == current->word) {
                current->frequency++;
                return;     
            }else if(s < current->word) {
                if(current->leftChild == nullptr) {
                    current->leftChild = new Node(s);
                    return;
                } else {
                    current = current->leftChild;
                    traversalCount++;
                }
            } else {
                if(current->rightChild == nullptr) {
                    current->rightChild = new Node(s);
                    return;
                } else {
                    current = current->rightChild;
                    traversalCount++;
                }
            }
        }
        return; 
    }
    void BST::remove(string s) {

        while(true){
            if(root == nullptr){
                return;
            }
            Node* currentNode = root;
            Node* parentNode = nullptr;
            traversalCount++; // count root traversal 
            // find the matching node 
            while (currentNode != nullptr && currentNode->word != s) {
                parentNode = currentNode;
                if (s < currentNode->word) {
                    currentNode = currentNode->leftChild;
                    traversalCount++;
                } else {
                    currentNode = currentNode->rightChild;
                    traversalCount++;
                }
            }
            if(currentNode == nullptr){
                return; // word not found 
            }
            // found the node to delete
            bool isLeftChild = false;
            if (parentNode != nullptr) {
                isLeftChild = (currentNode == parentNode->leftChild);
            }          
            if(currentNode->leftChild == nullptr && currentNode->rightChild == nullptr){ // case 0 no children
                if(parentNode == nullptr){ // deleting root node
                    root = nullptr;
                }else if(isLeftChild){
                    parentNode->leftChild = nullptr;    
                }else{
                    parentNode->rightChild = nullptr;
                }
                delete currentNode; 
                return;
            }
            // case 1 one child
            if(currentNode->leftChild == nullptr){
                if(parentNode == nullptr){ // deleting root node
                    root = currentNode->rightChild;
                }else if(isLeftChild){
                    parentNode->leftChild = currentNode->rightChild;
                }else{
                    parentNode->rightChild = currentNode->rightChild;
                }   
                delete currentNode;
                return;
            }
            // case 1 one child 
            if(currentNode->rightChild == nullptr){
                if(parentNode == nullptr){ // deleting root node
                    root = currentNode->leftChild;
                }else if(isLeftChild){
                    parentNode->leftChild = currentNode->leftChild;
                }else{  
                    parentNode->rightChild = currentNode->leftChild;
                }
                delete currentNode;
                return;
            }
            // case 2 two children  
            if (currentNode->leftChild != nullptr && currentNode->rightChild != nullptr) {
                // replace with smallest in right subtree
                Node* smallestNode = getSmallestNode(currentNode, currentNode->rightChild);
                string smallestValue = smallestNode->word;
                currentNode->word = smallestValue;
                int smallestFreq = smallestNode->frequency;

                currentNode->frequency = smallestFreq;
                delete smallestNode;
                return;
            }
        }
    }
    BST::Node* BST::getSmallestNode(BST::Node* parent, BST::Node* current) {
        traversalCount++;
        if(current == nullptr){
            return nullptr;
        }
        if(current->leftChild == nullptr){
            parent->leftChild = current->rightChild;
            return current;
        }
        return getSmallestNode(current, current->leftChild);
    }
    void BST::display() {
        display(root);
        cout << endl;
    }
    void BST::display(BST::Node* node) {
        cout << "[";
        if(node != nullptr){
            cout << node->word << " ";
            if(node->leftChild != nullptr || node->rightChild != nullptr){
                // if either null check which to print, print empty brackets for the other one 
                if(node->leftChild != nullptr){
                    display(node->leftChild);
                }
                else{
                    cout << "[]";
                }
                if(node->rightChild != nullptr){
                    display(node->rightChild);
                } 
                else{
                    cout << "[]";
                }
            }
        }
        cout << "]";
    }
    BST::Node* BST::search(string s, int& depth) {
        s = sanitizeWord(s);
        depth = 0; 
        Node* currentNode = root;
        traversalCount++; 
        while (currentNode != nullptr) {
            if (s == currentNode->word) {
                return currentNode;
            } else if (s < currentNode->word) {
                currentNode = currentNode->leftChild;
                depth++;
                traversalCount++;
            } else {
                currentNode = currentNode->rightChild;
                depth++;
                traversalCount++;   
            }
        }
        depth = -1; 
        return nullptr;
    }
    int BST::getTraversalCount() {
        return traversalCount;
    }

    string BST::sanitizeWord(string s) {
        string sanitizedStr = "";
        // remove apostrophes that arent before s or spaces
        for (unsigned long i = 0; i < s.length(); i++) {
            char ch = s[i]; 
            if (ispunct(ch)) {
                if(i == 0 || i == s.length() - 1) {
                    continue; 
                }
                if(ch == '\'') {
                    if(s[i+1] == 's' && (i + 1 == s.length() - 1)) {
                        i++; 
                        continue; 
                    }
                    sanitizedStr += ch;
                }
                //keep dashes
                else if(ch == '-') {
                    sanitizedStr += ch;
                } // remove all other punctuation
                else {
                    continue; 
                }
            }else{ 
                if(isdigit(ch)){
                    continue; 
                }
                sanitizedStr += tolower(ch);
            }
        }
        return sanitizedStr;
    }


