#include "HashTable.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>


WordEntry::WordEntry() : word(""), frequency(0), deleted(false)          
{
}

WordEntry::WordEntry(std::string w, int f) : word(w), frequency(f), deleted(false)
{
}


HashTable::HashTable() : table(401), count(0), collisions(0), totalProbes(0), maxProbes(0), searches(0)
{
}

std::string HashTable::normalize(const std::string& s) const
{
    std::string r;

    for (unsigned char c : s)
    {
        c = std::tolower(c);

        if (c != 'a' && c != 'e' && c != 'i' && c != 'o' && c != 'u')
            r += c;
    }

    return r;
}

unsigned int HashTable::hashWord(const std::string& s) const
{
    unsigned int h = 0;

    for (unsigned char c : s)
        h = h * 31 + c;

    return h % table.size();
}

int HashTable::find(const std::string& s) const
{
    std::string k = normalize(s);
    unsigned int start = hashWord(k);

    for (unsigned int n = 0; n < table.size(); n++)
    {
        unsigned int i = (start + n) % table.size();

        if (table[i].word.empty() && !table[i].deleted)
            return -1;

        if (!table[i].deleted && !table[i].word.empty() && normalize(table[i].word) == k)
            return (int)i;
    }

    return -1;
}

void HashTable::grow()
{
    std::vector<WordEntry> old = table;

    table.assign(old.size() * 2 + 1, WordEntry());
    count = 0;

    for (auto e : old)
    {
        if (!e.word.empty() && !e.deleted)
            add(e.word, e.frequency);
    }
}

bool HashTable::add(const std::string& w, int f)
{
    if (w.empty() || find(w) != -1)
        return false;

    if ((count + 1.0) / table.size() > 0.70)
        grow();

    unsigned int start = hashWord(normalize(w));

    int tomb = -1;

    for (unsigned int n = 0; n < table.size(); n++)
    {
        unsigned int i = (start + n) % table.size();

        if (table[i].deleted && tomb == -1)
            tomb = i;

        if (table[i].word.empty() && !table[i].deleted)
        {
            int at = (tomb == -1) ? (int)i : tomb;

            collisions += (int)n;

            table[at] = WordEntry(w, f);
            count++;
            return true;
        }
    }

    if (tomb != -1)
    {
        table[tomb] = WordEntry(w, f);
        count++;
        return true;
    }

    return false;
}

bool HashTable::remove(const std::string& w)
{
    int i = find(w);

    if (i < 0)
        return false;

    table[i].deleted = true;
    count--;
    return true;
}

bool HashTable::rename(const std::string& a, const std::string& b)
{
    int i = find(a);

    if (i < 0 || b.empty())
        return false;

    int j = find(b);
    if (j >= 0 && j != i)
        return false;

    table[i].word = b;
    return true;
}

bool HashTable::check(const std::string& w, std::string& preferred)
{
    std::string k = normalize(w);
    unsigned int start = hashWord(k);

    int probes = 0;

    for (unsigned int n = 0; n < table.size(); n++)
    {
        unsigned int i = (start + n) % table.size();
        probes++;

        if (table[i].word.empty() && !table[i].deleted)
            break;

        if (!table[i].deleted && !table[i].word.empty() && normalize(table[i].word) == k)
        {
            totalProbes += probes;
            searches++;
            maxProbes = std::max(maxProbes, probes);

            preferred = table[i].word;
            return true;
        }
    }

    totalProbes += probes;
    searches++;
    maxProbes = std::max(maxProbes, probes);
    return false;
}

void HashTable::learn(const std::string& w)
{
    int i = find(w);

    if (i >= 0)
        table[i].frequency++;
}

int HashTable::distance(const std::string& a, const std::string& b) const
{
    std::vector<std::vector<int>> d(a.size() + 1, std::vector<int>(b.size() + 1));

    for (int i = 0; i <= a.size(); i++)
        d[i][0] = i;

    for (int j = 0; j <= b.size(); j++)
        d[0][j] = j;

    for (int i = 1; i <= a.size(); i++)
    {
        for (int j = 1; j <= b.size(); j++)
        {
            d[i][j] = std::min({
                d[i - 1][j] + 1,                            // delete
                d[i][j - 1] + 1,                            // insert
                d[i - 1][j - 1] + (a[i - 1] != b[j - 1])    // replace
            });
        }
    }

    return d[a.size()][b.size()];
}

std::vector<std::string> HashTable::suggest(const std::string& w) const
{
    struct C
    {
        std::string w;
        double score;
    };

    std::vector<C> c;
    std::string k = normalize(w);

    for (auto e : table)
    {
        if (!e.word.empty() && !e.deleted)
        {
            int d = distance(k, normalize(e.word));

            if (d <= (k.size() < 5 ? 1 : 2))
            {
                c.push_back({ e.word, d * 10.0 - std::min(e.frequency, 100) * 0.03 });
            }
        }
    }

    std::sort(c.begin(), c.end(), [](C a, C b)
    {
        return a.score < b.score;
    });

    std::vector<std::string> out;
    for (int i = 0; i < c.size() && i < 3; i++)
        out.push_back(c[i].w);

    return out;
}

std::vector<std::string> HashTable::complete(const std::string& p) const
{
    std::vector<WordEntry> m;

    std::string q = p;
    for (char& c : q)
        c = std::tolower((unsigned char)c);

    for (auto e : table)
    {
        if (!e.word.empty() && !e.deleted)
        {
            std::string w = e.word;
            for (char& c : w)
                c = std::tolower((unsigned char)c);

            if (w.find(q) == 0)
                m.push_back(e);
        }
    }

    std::sort(m.begin(), m.end(), [](WordEntry a, WordEntry b)
    {
        return a.frequency > b.frequency;
    });

    std::vector<std::string> r;
    for (int i = 0; i < m.size() && i < 5; i++)
        r.push_back(m[i].word);

    return r;
}

void HashTable::stats() const
{
    std::cout << "Words: " << count << std::endl;
    std::cout << "Table size: " << table.size() << std::endl;
    std::cout << "Load factor: " << (double)count / table.size() << std::endl;
    std::cout << "Total collisions: " << collisions << std::endl;
    std::cout << "Average probes per search: " << (searches ? double(totalProbes) / searches : 0) << std::endl;
    std::cout << "Maximum probes observed: " << maxProbes << std::endl;

}

bool HashTable::load(const std::string& file)
{
    std::ifstream in(file);

    if (!in)
        return false;

    std::string w;
    int f;

    while (in >> w >> f)
        add(w, f);

    return true;
}

bool HashTable::save(const std::string& file) const
{
    std::ofstream out(file);

    if (!out)
        return false;

    for (auto e : table)
    {
        if (!e.word.empty() && !e.deleted)
            out << e.word << " " << e.frequency << "\n";
    }

    return true;
}