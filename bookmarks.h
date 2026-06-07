#ifndef BOOKMARKS_H
#define BOOKMARKS_H

#include <iostream>
#include <string>

#include <pqxx/pqxx>
#include <pqxx/except.hxx>

using namespace std;

void writeBookmark(string cc, const char* key);
void readBookmarks(string cc, const char* key);


#endif