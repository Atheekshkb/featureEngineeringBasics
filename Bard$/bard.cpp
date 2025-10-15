#include "bard.h"
#include <iostream>
#include <fstream>
#include <cctype>

// Word constructor
Word::Word(const std::string& w) : word(w), frequency(0), next(nullptr) {}

// LengthGroup constructor  
LengthGroup::LengthGroup(int len) : length(len), wordHead(nullptr), next(nullptr) {}

// Bard constructor
Bard::Bard() : head(nullptr) {}

// Bard destructor
Bard::~Bard(){
    LengthGroup* curr = head;
    while(curr != nullptr){
        LengthGroup* nextGroup = curr->next;
        
        // Delete all words in this group
        Word* wordCurr = curr->wordHead;
        while(wordCurr != nullptr){
            Word* nextWord = wordCurr->next;
            delete wordCurr;
            wordCurr = nextWord;
        }
        
        delete curr;
        curr = nextGroup;
    }
}

LengthGroup* Bard::findGroup(int len){
    LengthGroup* curr = head;
    while(curr != nullptr){
        if(curr->length == len){
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

LengthGroup* Bard::createGroup(int len){
    LengthGroup* newGroup = new LengthGroup(len);
    
    // Insert at head
    if(head == nullptr || head->length < len){
        newGroup->next = head;
        head = newGroup;
        return newGroup;
    }
    
    // Find position to insert
    LengthGroup* curr = head;
    LengthGroup* prev = nullptr;
    
    while(curr != nullptr && curr->length > len){
        prev = curr;
        curr = curr->next;
    }
    
    // Insert between prev and curr
    if(prev != nullptr){
        prev->next = newGroup;
        newGroup->next = curr;
    }
    
    return newGroup;
}

void Bard::insertWord(const std::string& word, int len){
    // Step 1: find group or create a new one
    LengthGroup* group = findGroup(len);
    if (group == nullptr){
        group = createGroup(len);
    }
    
    // Step 2: word search in THAT group check if word exists
    Word* curr = group->wordHead;
    Word* prev = nullptr;
    
    while(curr != nullptr && curr->word < word){
        prev = curr;
        curr = curr->next;
    }
    
    if(curr != nullptr && curr->word == word){
        curr->frequency++;
        return;
    }
    
    // Step 3: at this point if word is not found that means need to create
    Word* newWord = new Word(word);
    // Step 4: insert at the head of the groups list
    
    if(prev == nullptr){
        newWord->next = group->wordHead;
        group->wordHead = newWord;
    } else {
        newWord->next = curr;
        prev->next = newWord;
    }
}

void Bard::sortGroup(LengthGroup* group){
    if(group->wordHead == nullptr || group -> wordHead == nullptr){
        return; // null sets and singleton groups dont need to be sorted
    }
    bool swapped;
    do {
        swapped = false;
        Word* curr = group->wordHead;
        Word* prev = nullptr;
        
        // go through list
        while(curr != nullptr && curr->next != nullptr) {
            if(curr->frequency < curr->next->frequency){
                Word* nextWord = curr->next;
                
                // swap positions
                curr->next = nextWord->next;
                nextWord->next = curr;
                
                // update previous pointer making sure you are swapping correctly
                if(prev == nullptr){
                    group->wordHead = nextWord;
                } else {
                    prev->next = nextWord;
                }
                
                swapped = true;
                prev = nextWord;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }
    } while (swapped); // since swapped is set to true first iteration runs
}

void Bard::readFile(const std::string& filename){
    std::ifstream file(filename);
    if(!file.is_open()){
        std::cerr << "Error opening file: " << filename << std::endl;
        return;
    }
    
    std::string word;
    while(file >> word){
        int len = word.length();
        if(len >= 5){
            insertWord(word, len);
        }
    }
    
    file.close();
    
    // Sort all groups
    LengthGroup* curr = head;
    while(curr != nullptr){
        sortGroup(curr);
        curr = curr->next;
    }
}

std::string Bard::bardQuery(int k, int l){
    // step1: find the right group using length keep check if null
    LengthGroup* group = findGroup(k);
    // std::cout << "group length" << k << std::endl;
    // Word* t = group->wordHead;
    // int i = 0;
    // while (t){
    //   std::cout << i << " " << t->word << " " << t->frequency << std::endl;
    //   t = t->next;
    //   i++;
    // }
    
    if (group == nullptr || group->wordHead == nullptr){
        return "-"; // no words this length exist
    }
    
    // step2: already sorted so go to the first word of the group
    Word* curr = group->wordHead;
    int rank = 0;
    
    // step3: iterate in the length group and return curr->word with rank
    while(curr != nullptr){
        if (rank == l){
            return curr->word;
        }
        rank++; // up position on list
        curr = curr->next; // up to the next node
    }
    
    // step4: handle if the rank is not represented
    return "-";
}
