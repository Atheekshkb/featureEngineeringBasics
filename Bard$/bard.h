#ifndef BARD_H
#define BARD_H

#include <string>

struct Word {
    std::string word;
    int frequency;
    Word* next;
    
    Word(const std::string& w);
};

struct LengthGroup {
    int length;
    Word* wordHead;
    LengthGroup* next;
    
    LengthGroup(int len);
};

class Bard {
private:
    LengthGroup* head;
    
    LengthGroup* findGroup(int len);
    LengthGroup* createGroup(int len);
    void sortGroup(LengthGroup* group);
    
public:
    Bard();
    ~Bard();
    
    void insertWord(const std::string& word, int len);
    void readFile(const std::string& filename);
    std::string bardQuery(int k, int l);
};

#endif
