#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
#include <vector>


struct WordEntry
{
    std::string word;
    int frequency;
    bool deleted;

    WordEntry();
    WordEntry(std::string w, int f);
};

class HashTable
{
private:

    std::vector<WordEntry> table;
    int count;
    int collisions;
    long long totalProbes;
    int maxProbes;
    int searches;

    std::string normalize(const std::string& s) const;

    unsigned int hashWord(const std::string& s) const;
    int find(const std::string& s) const;

    void grow();

    int distance(const std::string& a, const std::string& b) const;

public:

    HashTable();

    bool load(const std::string& file);
    bool save(const std::string& file) const;
    bool add(const std::string& w, int f = 1);
    bool remove(const std::string& w);
    bool rename(const std::string& a, const std::string& b);
    bool check(const std::string& w, std::string& preferred);
    void learn(const std::string& w);

    std::vector<std::string> suggest(const std::string& w) const;
    std::vector<std::string> complete(const std::string& prefix) const;

    void stats() const;
};

#endif