#include<iostream>
#include<string>
#include <fstream>
#include <set>
#include <vector>
using namespace std;

// ----------- ENCRYPT / DECRYPT FUNCTION -----------
string encryptDecrypt(string data)
{
    char key = 'K'; // simple key
    for (int i = 0; i < data.size(); i++)
    {
        data[i] = data[i] ^ key;
    }
    return data;
}

int main(){
    string username;
string password;
string loginuser;
string loginpass;
    int menu;

while (true)
{
        cout << "\n---------Main menu---------\nchoose what you want. \n1-- register. \n2-- login. \n3-- exit. \nchoose-- ";
        if (!(cin >> menu)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\ninvalid input, please enter a number." << endl;
            continue;
        }

   //-----------------REGISTER------------------
        if (menu == 1)
    {
        // Read all existing usernames into a set for quick lookup
        set<string> existingUsers;
        ifstream file("data.txt");
        string fileuser, filepass;
        while (file >> fileuser >> filepass) {
            existingUsers.insert(fileuser);
        }
        file.close();

        while (true)
        {
                cout << "enter username :";
            cin >> username;

            if (existingUsers.find(username) != existingUsers.end())
            {
                cout << "\nusername already exist try a different one. " << endl;
                continue;
            }
           
                cout << "enter password :";
                cin >> password;

                // encrypt password before saving
                string encryptedPass = encryptDecrypt(password);

                ofstream outfile("data.txt", ios::app);
                outfile << username << " " << encryptedPass << endl;
                outfile.close();
                cout << "user registered successfully." << endl;
                break;
        }
    }

    //------------LOGIN----------------
     else if (menu == 2)
    {
            int limit = 0;

        while (limit < 3)
        {
        cout << "enter username to login :";
        cin >> loginuser;
                cout << "enter password to login :";
        cin >> loginpass;

                // encrypt entered password to compare
         string encryptedInput = encryptDecrypt(loginpass);

                ifstream file("data.txt");
                string fileuser, filepass;
                bool found = false;

        while (file >> fileuser >> filepass)
        {
            if (fileuser == loginuser && filepass == encryptedInput)
            {
            found = true;
            break;
            }
        }
         file.close();

         //------------LOGIN SUCCESS------------
        if (found)
        {
                    string currentuser = loginuser;
                    string webuser, webname, webpass;
            cout << "\n----------\naccess granted." << endl;

            //---------------DASHBOARD------------
                    bool loggedOut = false;
                    while (!loggedOut)
            {
                int dash;
               
                        cout << "\n-----Dashboard-----" << endl;
                        cout << "1- Add new credential.\n2- View my credentials.\n3- Delete a credential.\n4- Logout.\nChoose :";
                        if (!(cin >> dash)) {
                            cin.clear();
                            cin.ignore(10000, '\n');
                            cout << "\ninvalid input, please enter a number." << endl;
                            continue;
                        }

                //--------------ADD CREDENTIALS---------------
                if (dash == 1)
                {
                            cout << "\n-----Add new website credential.-----";
                            cout << "\nEnter website username :";
                    cin >> webuser;
                            cout << "\nEnter website name :";
                    cin >> webname;
                    cout << "\nEnter website password :";
                    cin >> webpass;

                            // encrypt before saving
                        webpass = encryptDecrypt(webpass);

                            ofstream cfile("credentials.txt", ios::app);
                    cfile << currentuser << " " << webuser << " " << webname << " " << webpass << endl;
                    cfile.close();
                    cout << "--------------------------" << endl;
                            cout << "Your Credentials are saved successfully." << endl;
                }

                //--------------VIEW CREDENTIALS------------
                else if (dash == 2)
                {
                            cout << "\n-----Your credentials are:-----" << endl;
                            ifstream cfile("credentials.txt");
                            string creduser, credwebuser, credwebname, credwebpass;
                    bool foundany = false;
                            int index = 1;
                            while (cfile >> creduser >> credwebuser >> credwebname >> credwebpass)
                    {
                                if (creduser == currentuser)
                        {
                                string decryptedPass = encryptDecrypt(credwebpass);
                                    cout << "\n[" << index << "] Website     : " << credwebname;
                                    cout << "\n    Username   : " << credwebuser;
                                    cout << "\n    Password   : " << decryptedPass;
                            cout << "\n----------------------------\n";
                            foundany = true;
                                    index++;
                        }
                    }
                    cfile.close();
                    
                     if (!foundany)
                        {
                                cout << "no credentials found." << endl;
                        }
                        }

                        //--------------DELETE CREDENTIAL-----------
                        else if (dash == 3)
                        {
                            // First, load and display the user's credentials
                            vector<tuple<string,string,string,string>> allCreds;
                            vector<int> userCredIndices; // indices in allCreds that belong to currentuser

                            ifstream cfile("credentials.txt");
                            string creduser, credwebuser, credwebname, credwebpass;
                            while (cfile >> creduser >> credwebuser >> credwebname >> credwebpass)
                            {
                                allCreds.push_back({creduser, credwebuser, credwebname, credwebpass});
                            }
                            cfile.close();

                            // Show only current user's credentials
                            cout << "\n-----Delete a credential-----" << endl;
                            int displayNum = 1;
                            for (int i = 0; i < (int)allCreds.size(); i++)
                            {
                                if (get<0>(allCreds[i]) == currentuser)
                                {
                                    string decryptedPass = encryptDecrypt(get<3>(allCreds[i]));
                                    cout << "\n[" << displayNum << "] Website     : " << get<2>(allCreds[i]);
                                    cout << "\n    Username   : " << get<1>(allCreds[i]);
                                    cout << "\n    Password   : " << decryptedPass;
                                    cout << "\n----------------------------\n";
                                    userCredIndices.push_back(i);
                                    displayNum++;
                                }
                            }

                            if (userCredIndices.empty())
                            {
                                cout << "You have no credentials to delete." << endl;
                                continue;
                            }

                            cout << "Enter the number of the credential to delete (0 to cancel): ";
                            int delChoice;
                            if (!(cin >> delChoice)) {
                                cin.clear();
                                cin.ignore(10000, '\n');
                                cout << "Invalid input." << endl;
                                continue;
                            }

                            if (delChoice == 0)
                            {
                                cout << "Deletion cancelled." << endl;
                                continue;
                            }

                            if (delChoice < 1 || delChoice > (int)userCredIndices.size())
                            {
                                cout << "Invalid selection." << endl;
                                continue;
                            }

                            // Remove the chosen entry
                            int removeIndex = userCredIndices[delChoice - 1];
                            allCreds.erase(allCreds.begin() + removeIndex);

                            // Rewrite credentials.txt without the deleted entry
                            ofstream outfile("credentials.txt");
                            for (auto& cred : allCreds)
                            {
                                outfile << get<0>(cred) << " " << get<1>(cred) << " "
                                        << get<2>(cred) << " " << get<3>(cred) << endl;
                            }
                            outfile.close();
                            cout << "Credential deleted successfully." << endl;
                }

                //------------LOGOUT--------------
                        else if (dash == 4)
                {
                    cout << "logging out...." << endl;
                            loggedOut = true;
                }
                else 
                {
                            cout << "\ninvalid input. input can only be: 1,2,3,4." << endl;
                        }
            }
                    break; // exit the login attempt loop after successful login+logout
        }

        //----------------LOGIN FAIL----------------
        else {
                    cout << "\n----------\ninvalid credentials";
            limit++;
                    if (limit < 3)
            {
               cout << " ,try again.\n";
            }
        }
    }
      
      if (limit == 3)
            {
                cout << "\ntoo many failed attempts, account locked temporarily. \nexiting program......  " << endl;
                break;
            }
        }  
        
        //--------------EXIT----------------
        else if (menu == 3)
        {
            cout << "exiting......" << endl;
            break;
        }
        else
        {
            cout << "\ninvalid input. please choose 1, 2, or 3." << endl;
        }
   }
return 0;
}