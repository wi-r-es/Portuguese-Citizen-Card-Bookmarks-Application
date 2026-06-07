#include "eidlib.h"
#include "eidlibException.h"
#include "eidErrors.h"
#include <iostream>
#include <cstdlib>      // getenv

#include "bookmarks.h"
#include "users.h"
#include "database.h"
#include "securekey.h"

#include <pqxx/pqxx> 

#include <limits.h>
#include <stdlib.h>

#include <unistd.h>




using namespace eIDMW;

static bool userAuthenticated = false;
static int readerIndex = 0;

std::string connString = "host=localhost port=5431 dbname=bookmarks user=postgres password=secret"; //convert these into conf file so no hardcoded credentials

constexpr const char* PEPPER = "secret pepper";

void cardEventHandler(long lRet, unsigned long ulState, void *callbackData)
{
    int cardState = (int)ulState & 0x0000FFFF;

    if ((cardState & 0x20) != 0)
    {
        std::cout << "Card inserted" << std::endl;
        userAuthenticated = true;
    }
    else {
        std::cout << "Card removed or not present. Exit" << std::endl;
        system("rm -f tmp.jpg");
        PTEID_ReleaseSDK();
        exit(EXIT_SUCCESS);
    }
}


bool validateCertificates(PTEID_EIDCard &card)
{

    bool rv = false;

    std::cout << "Validating Certificates" << std::endl;
    
    PTEID_CertifStatus rootCertStatus = card.getCertificates().getRoot().getStatus(false,true);
    PTEID_CertifStatus caCertStatus = card.getCertificates().getCA().getStatus(false,true);
    PTEID_CertifStatus certStatus = card.getCertificates().getRoot().getStatus(false,true);

    if(rootCertStatus == PTEID_CERTIF_STATUS_VALID && caCertStatus == PTEID_CERTIF_STATUS_VALID && certStatus == PTEID_CERTIF_STATUS_VALID)
    {
        std::cout << "Valid Certificates Issued from Root CA " <<  card.getCertificates().getRoot().getIssuerName() << std::endl;
        rv = true;
    }
    else
    {
        std::cout << "Atleast One Invalid Certificate" << std::endl;
    }
    

    rv = true;
    return rv;

}

bool authenticateUser(string *userId)
{

   PTEID_ReaderSet &readerSet = PTEID_ReaderSet::instance();
   PTEID_ReaderContext& context = readerSet.getReaderByNum(readerIndex);

   PTEID_EIDCard &card = context.getEIDCard();
   PTEID_EId& eid = card.getID();
    
    if(!validateCertificates(card))
    {
        return false;
    }

    std::string nome = eid.getGivenName();
    std::cout << "Welcome " << nome << std::endl;


    
    PTEID_Pins& pins = card.getPins();
    PTEID_Pin& pin = pins.getPinByPinRef(PTEID_Pin::AUTH_PIN); //Auth Pin

    unsigned long triesLeft = pin.getTriesLeft();
    cout << "TRIES LEFT " << triesLeft << endl;

    bool validPin = false;

    while(triesLeft > 1 && !validPin)
    {   try {
            validPin = pin.verifyPin();
            cout << "result " << (validPin? "SUCCESS" : "FAILRUE") << endl;
        }
        catch(const PTEID_Exception &e){
            switch(e.GetError()){
                case EIDMW_ERR_PIN_CANCEL:
                    cerr << "Pin entrty casncelled" << endl;
                    break;
                case EIDMW_ERR_PIN_BLOCKED:
                    cerr << "PIND is blocked!" << endl;
                    break;
                case EIDMW_ERR_PIN_BAD:
                    cerr << "incorrect pin..." << endl;
                    break;
                case EIDMW_ERR_TIMEOUT:
                    cerr << "pin entry timed out" << endl;
                    break;
                case EIDMW_ERR_CMD_NOT_ALLOWED:
                    cerr << "Card command not allowed" << endl;
                case EIDMW_WRONG_PIN_FORMAT:
                    cerr << "wrong pin format" << endl;
                default:
                    throw e;
            }
        }
        

    }

    if(!validPin){ cout<<"invalid pin. tries left: "<<triesLeft << endl; return false;}

    string cc = eid.getDocumentNumber(); //replace with CC id call
    cout << "before removing extra data: " << cc << '\n';
    size_t index = cc.find_first_of(" ");
    cc.erase(index);
    cout << "after removing extra data: " << cc << '\n';



    auto user = findUser(cc.c_str());
    if(user.has_value()){
        cout << "Found user on database: " << user.value() << endl;
        *userId = user.value();
    } else {
        cout << "user not found creaeting one" << endl;
        *userId = registerUser(cc.c_str());
    }

    
    //todo only open this in opencv;
    std::string pathToImage = "tmp.jpg";
    //getPhotoObj().getphoto().writeToFile(pathToImage.c_str());

    return  true;

}




void appLoop(PTEID_ReaderContext *context, string userId)
{

    int choice;

    //deconstructor automatically zeroes key
    SecureKey key(context->getEIDCard(), "my--utopian-key-that-would-be-generated-per-client-and-saved-ion-the-db");
    printf("KEY %s\n", key.get());
    do {
        std::cout << "\nMenu:\n";
        std::cout << "1. Check bookmarks\n";
        std::cout << "2. Write a new bookmark\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter your choice: ";

        std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
            case 1:
                readBookmarks(userId,key.get());
                break;
            case 2:
                writeBookmark(userId,key.get());
                break;
            case 0:
                std::cout << "Exiting!\n";
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

}

int appInit()
{

    string userId;
    //unsigned char key[384] = {0}; //size to confirm

    static string conninfo = "host=localhost port=5431 dbname=bookmarks user=postgres password=secret";


    try
    {
        cout <<"connecting to databse" << endl;
        Database::instance().connect(conninfo);
        cout << "connected to database" << endl;
        
        PTEID_ReaderSet &readerSet = PTEID_ReaderSet::instance();
        PTEID_ReaderContext& context = readerSet.getReaderByNum(readerIndex);
        context.SetEventCallback(cardEventHandler, NULL);


        if(context.isCardPresent())
        {
            if(authenticateUser(&userId))
            {
                appLoop(&context, userId);
            }
        }
        else
        {
            cout << "No Card Detected. Exiting." << endl;
            return -1;
        }

        cout << "closing connection to database" << endl;
        Database::instance().disconnect();
    
    } 
    catch(PTEID_ExCardBadType &e){
            cout << "card bad type?? " << e.GetError()<< "msg: " << e.GetMessage() << endl;
    }
    catch(PTEID_Exception &e){
        switch(e.GetError()){
            case EIDMW_ERR_BAD_USAGE:
                cerr << "bad usg of a function apperently..." << e.GetMessage() << endl;
            default:
                cerr << "PTEID EXCEPTION error [" << e.GetError()<< "]: " << e.GetMessage() << endl;

        }
    }
    catch(pqxx::broken_connection& e)
    {
        cerr << "Connection error: " << e.what() << endl;
        return -1;
    } 
    catch(pqxx::sql_error& e){
        cerr << "sql error: " << e.what() << '\n';
        cerr << "query: " << e.query() << endl;
    }
    catch(...)
    {
        cout << "Reader or Context Error. Exiting." << endl;
        return -1;
    }
    
    return 0;
}



int main(int argc, char **argv)
{

    int rv = 0;

    if(argc > 2)
    {
        printf("usage ./bookmarks [-r reader_index]");
        printf("\t reader_index: USB Card Reader Index");
        return -1;
    }
    //initialize libsodium once at startup
    if (sodium_init() < 0 ){
        cerr<<"failed to init libsodium" << endl;
        return -1;
    }
    if (!initPepper()) {
        std::cerr << "Set CC_HASH_PEPPER environment variable" << std::endl;
        return 1;
    }

    // this shinanigang fcking works!, let it be! 
    unsetenv("LD_LIBRARY_PATH");
    unsetenv("GTK_PATH");
    unsetenv("QT_PLUGIN_PATH");
    PTEID_InitSDK();
    

    if(argc == 2)
    {
        readerIndex = stoi(string(argv[1]));
    }

    rv = appInit();

    PTEID_ReleaseSDK();

    return rv;
}