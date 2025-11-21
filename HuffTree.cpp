#include <iostream>
#include <stdio.h>
#include <string.h>
#include <iomanip>
using namespace std;

class node
{
public: 
    //node declaration
    int character;
    int frequency;
    node* left;
    node* right;

    node(int character, int frequency)
    {
        //create node with no children
        this->character = character;
        this->frequency = frequency;
        left = right = nullptr;
    }
};

class heap
{
public:
    //create priority queue
    int max_size = 100, elements = 0;
    node *pq[100];
    bool overflow = false, underflow = false;

    heap()
    {
        //fill pq with nothing but allows us to add nodes at any postion
        for (int i = 0; i < max_size; i++) { 
            this->pq[i] = nullptr;
        }
    }

    int size() {
        return elements;
    }

    //inserts a node at the base and then brings it up the tree to proper min heap position
    void insert_node(node* tmpnode) {
        if(size() < max_size) 
        {
            //place at end
            int pos = size();

            while (pos > 0)
            {
                //if even you're the right child
                if (pos % 2 == 0) {
                    //if you're smaller than your parent move your parent to your position
                    if (tmpnode->frequency < pq[(pos-2)/2]->frequency) {
                        pq[pos] = pq[(pos-2)/2];
                        //move your position to your parents, but don't insert yourself its wastefull. (Rhodes email)
                        pos = (pos-2)/2;
                    } /*if bigger*/else break;
                //if odd you're the left
                } else {
                    //if you're smaller than your parent move your parent to your position
                    if (tmpnode->frequency < pq[(pos-1)/2]->frequency) {
                        pq[pos] = pq[(pos-1)/2];
                        //move your position to your parents, but don't insert yourself its wastefull. (Rhodes email)
                        pos = (pos-1)/2;
                    } /*if bigger*/else break;
                }
            }
        
            //once you're in the right position add yourself to the array and increase size
            pq[pos] = tmpnode;
            elements++;
        }
        else overflow = true;

        return;
    }

    node* delete_node() {
        if (size() > 0) {
                //save smallest node
                node* tmpnode = pq[0];

                //move last (large) node to top to kickstart reorganization
                pq[0] = pq[elements-1];
                elements--;

                //sort the min heap back to regular position
                heapify(0);

                return tmpnode;
        } 
        else underflow = true;

        return nullptr;
    }

    void heapify(int idx) {
        //originally define large node placed as root as parent
        int parent = idx;
        int left = idx * 2 + 1;
        int right = idx * 2 + 2;

        //make any smaller children the parent
        if(left < size() && pq[left]->frequency < pq[parent]->frequency) parent = left;

        if(right < size() && pq[right]->frequency < pq[parent]->frequency) parent = right;

        //if there was a smaller child
        if(parent != idx) {
        //swap parent and child
        node* tmp = pq[parent];
        pq[parent] = pq[idx];
        pq[idx] = tmp;
        //send back in old node that has moved down tree
        heapify(parent);
        }

        return;
    }

};

//create huffman tree from min heap
node* huffman_tree(heap* H) {
    //run until heap is drained
    while (H->size() > 1) {
        //pop two smallest and label them as left and right child
        node* left = H->delete_node();
        node* right = H->delete_node();

        //make a parent whos frequency is their sum per huffman tree structure
        node* parent = new node('\0', left->frequency + right->frequency);
        //add its children
        parent->left = left;
        parent->right = right;

        //finally put it back into the heap so it's frequency can be compared to other's and made a child
        H->insert_node(parent);
    }
    //finally delete the last node, this returns us a pointer to the root of the huff tree
    return H->delete_node();
}

void get_codes(node* root, string code, string codes[26]) {
    //if we reach a leaf node, store the path to ge there
    if (!root->left && !root->right) {
        //this will give us the index of the spot in codes array that a letter vaue correpsonds to
        codes[root->character - 'A'] = code;
        return;
    }

    //if its not a leaf, instance the function for the left and right children
    //and add to it's code
    get_codes(root->left, code + "0", codes);
    get_codes(root->right, code + "1", codes);
}

int main() {
    heap* min_heap = new heap();

    //our data
    char letters[26] = {'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z'};
    int frequencies[26] = {77,17,32,42,120,24,17,50,76,4,7,42,24,67,67,20,5,59,67,85,37,12,22,4,22,2};
    //empty codes array, will be filled with corresponding codes for each node
    string codes[26];

    //create min heap
    for (int i = 0; i < 26; i++)
        min_heap->insert_node(new node(letters[i], frequencies[i]));

    //take min heap and make a huffman tree
    node* huff_root = huffman_tree(min_heap);

    //get the codes for all letters in the huffman tree
    get_codes(huff_root, "", codes);

    //sum of final column
    int sum = 0;
    //Basic output format using <iomanip> for clean formatting
    //make 5 left aligned coumns of width 10
    cout << left;
    cout << setw(10) << "Letter" << setw(10) << "Frequency" << setw(10) << "Code" << setw(10) << "Length" << setw(10) << "Freq X Len" << endl;
    cout << "---------------------------------------------------" << endl;
    //for each letter
    for(int i = 0; i < 26; i++) {
        //sum up the last column
        sum += frequencies[i] * codes[i].length();
        //5 left aligned width 10 columns, display our data
        cout << setw(10) << letters[i] << setw(10) << frequencies[i] << setw(10) << codes[i] << setw(10) << codes[i].length() << setw(10) << frequencies[i] * codes[i].length() << endl;
    }
    //finally last line is sum
    cout << right << setw(40) << "Sum = " << sum << endl;

    return 0;
}