#include "bookmarks.h"
#include "database.h"


void writeBookmark(string userId, const char* key)
{
    pqxx::result r;
    pqxx::work w(Database::instance().connection());
    string bookmark;
    // fflush(stdin);
    cout << "Bookmark to save: ";
    getline(cin, bookmark);
    cout << "You enter the following bookmark: " << bookmark << "\n";
    cout << "Do you confirm your input(y/n)\n";
    cout << "Confirm your choice: ";
    char choice;
    cin >> choice;
    cin.ignore();
    switch (choice) {
        case 'y':
            cout << "saving bookmark to db" << endl;
            //todo get user, input, encrypt using key, insert.
            r = w.exec_prepared("bookmark_insert", userId, bookmark, key);
            w.commit();
            cout << "Affected rows: " << r.affected_rows() << endl;
            break;
        case 'n':
            cout << "going to main menu"<<endl;
            break;
        default:
            cout << "Invalid choice. Try again.\n";
    }
    
    return;
}

void readBookmarks(string userId, const char* key)
{
    pqxx::work w(Database::instance().connection());
    pqxx::result r = w.exec_prepared("bookmarks_select", key,userId);

    for(auto const &row : r)
    {
        auto text = row[0];
        auto timestamp = row[1];

        cout << timestamp.as<string>() << ":" << text.as<string>() << endl;
    }
}