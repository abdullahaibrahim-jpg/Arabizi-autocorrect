/*
 CSCE 1101 Assignment 2 - Arabizi Autocorrect
 Team names and AUC IDs: ADD THREE TEAM MEMBERS HERE.

 Overview: The program loads dictionary.txt into our HashTable class. The menu
 provides sentence checking, file checking, suggestions, autocomplete, dictionary
 editing, statistics and saving.

 Feature map: F1 load/save: HashTable::load/save. F2 table: HashTable class,
 add/find/grow/remove/stats. F3 variants: normalize. Supported kinds: omitted
 vowels (3ayez/3ayz), vowel choice (mesh/mish), short form (mesh/msh), and capital
 letters (ANA/ana). The vowel rule may match unrelated words. F4 checkSentence
 and checkFile. F5 suggest: edit distance ranks closeness first and frequency
 gives common words a small advantage. F6 complete. F7 add/remove/rename/learn/save.
 F8 main menu and input checks.

 Dictionary method: starter list made from everyday Egyptian chat words and
 commonly mixed English words. Frequencies are estimates, with common words
 assigned higher values. A recognized word gains one frequency point.
 Hash design: multiply by 31 and add each character, including digits. Linear
 probing checks the next slot. Grow above 70% load. Deleted slots stay marked
 as tombstones so later searches do not stop too early.
 Compile: g++ -std=c++17 main.cpp HashTable.cpp -o autocorrect
 Run: ./autocorrect. Keep dictionary.txt in the same folder.
 Limitations: vowel removal can cause false matches; suggestions are basic.
 AI log: AI helped draft code and sample words. Review and understand all code.
 Submit the AI word-list conversation separately as required by the assignment.
*/
#include "HashTable.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>
#include <limits>
std::string clean(const std::string& s){std::string r;for(unsigned char c:s)if(std::isalnum(c))r+=c;return r;}
// Check each word. Punctuation is removed before looking it up.
void checkSentence(HashTable& h,const std::string& line){std::stringstream ss(line);std::string w;while(ss>>w){w=clean(w);if(w.empty())continue;std::string preferred;if(h.check(w,preferred)){std::cout<<w<<" : "<<(w==preferred?"Correct":"Variant; preferred spelling: "+preferred)<<"\n";h.learn(w);}else{auto s=h.suggest(w);std::cout<<w<<" : Unknown";if(s.empty())std::cout<<" (no close suggestion)";else{std::cout<<"; suggestions: ";for(int i=0;i<s.size();i++)std::cout<<(i?", ":"")<<s[i];}std::cout<<"\n";}}}
// A text file is checked one line at a time.
void checkFile(HashTable& h){std::string name;std::cout<<"File name: ";std::getline(std::cin,name);std::ifstream in(name);if(!in){std::cout<<"Cannot open file.\n";return;}std::string line;int n=1;while(std::getline(in,line)){std::cout<<"Sentence "<<n++<<":\n";checkSentence(h,line);}}
int main(){HashTable h;if(!h.load("dictionary.txt")){std::cout<<"dictionary.txt not found.\n";return 1;}int c=-1;while(c!=0){std::cout<<"\n1 Check sentence\n2 Check text file\n3 Autocomplete\n4 Add word\n5 Delete word\n6 Change spelling\n7 Statistics\n8 Save\n0 Exit\nChoice: ";if(!(std::cin>>c)){std::cin.clear();std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');std::cout<<"Enter a menu number.\n";continue;}std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');if(c==1){std::string s;std::cout<<"Sentence: ";std::getline(std::cin,s);checkSentence(h,s);}else if(c==2)checkFile(h);else if(c==3){std::string p;std::cout<<"Prefix (at least 2 chars): ";std::getline(std::cin,p);if(p.size()<2)std::cout<<"Enter at least two characters.\n";else{auto r=h.complete(p);for(auto w:r)std::cout<<w<<"\n";if(r.empty())std::cout<<"No matches.\n";}}else if(c==4){std::string w;std::cout<<"Word: ";std::getline(std::cin,w);std::cout<<(h.add(w)?"Added.\n":"Could not add word.\n");}else if(c==5){std::string w;std::cout<<"Word: ";std::getline(std::cin,w);std::cout<<(h.remove(w)?"Deleted.\n":"Not found.\n");}else if(c==6){std::string a,b;std::cout<<"Old spelling: ";std::getline(std::cin,a);std::cout<<"New spelling: ";std::getline(std::cin,b);std::cout<<(h.rename(a,b)?"Changed.\n":"Could not change.\n");}else if(c==7)h.stats();else if(c==8)std::cout<<(h.save("dictionary.txt")?"Saved.\n":"Save failed.\n");else if(c==0){h.save("dictionary.txt");std::cout<<"Saved. Bye.\n";}else std::cout<<"Invalid choice.\n";}return 0;}
