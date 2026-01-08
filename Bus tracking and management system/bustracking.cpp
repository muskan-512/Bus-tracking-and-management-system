#include<iostream>
#include<fstream>
#include <map>
#include <vector>
#include <sstream>
#include <iomanip>
#include <string>
using namespace std;

class Route_entry
{
public:
    string date;
    string Route_ID;
    string Bus_ID;
    string Driver_ID;
    string Conductor_ID;
    string Time;

    Route_entry() = default;

    Route_entry(string date_,string Route_ID_,string Bus_ID_,string Drive_ID_,string Conductor_ID_,string Time_)
    {
        date=date_;
    Time=Time_;
    Route_ID=Route_ID_;
     Bus_ID=Bus_ID_;
      Driver_ID=Drive_ID_;
      Conductor_ID=Conductor_ID_;
      }
};

bool isnum(string p_number)
{
    if(p_number.empty())
        return false;
    for(char ch:p_number)
        if(!isdigit(ch))
        return false;
    return true;
}

map<string, string> credentials_map;
vector<Route_entry> route_list;

void enter_user_data(string u_name, string pwd)
{
    if (credentials_map.find(u_name) != credentials_map.end())
    {
        cout << "User ID already exists! Try a different one." << endl;
        return;
    }
    ofstream outfile("user_data.csv", ios::app);
    if (!outfile.is_open())
    {
        cerr << "Error opening file for writing!" << endl;
        return;
    }
    outfile << u_name << "," << pwd << endl;
    outfile.close();
    credentials_map[u_name] = pwd;
    cout<<"YOU HAVE SUCESSFULLY REGISTERED IN THE APP!!"<<endl;
}
void load_user_data()
{
    ifstream inputFile("user_data.csv");
    string line;
    while (getline(inputFile, line))
    {
        stringstream ss(line);
        string user, pass;
        if (getline(ss, user, ',') && getline(ss, pass))
        {
            credentials_map[user] = pass;
        }
       // cout<<user<<endl;
       // cout<<pass<<endl;
    }
}

bool validate_password(string userid,string pwd)
{
    auto user=credentials_map.find(userid);
    if (user!=credentials_map.end())
        return user->second==pwd;
    return false;
}

void save_route_to_file(Route_entry route)
{
    ofstream outfile("routes.csv", ios::app);
    if (!outfile.is_open()) {
        cerr << "Error opening routes.csv for writing!" << endl;
        return;
    }
    outfile << route.date << ","
            << route.Route_ID << ","
            << route.Bus_ID << ","
            << route.Driver_ID << ","
            << route.Conductor_ID << ","
            << route.Time << endl;
    outfile.close();
    cout << "Route saved successfully!" << endl;
}

void load_route_data()
{
    ifstream infile("routes.csv");
    string line;
    while (getline(infile, line))
    {
        if (line.empty())
            continue;
        stringstream ss(line);
        string date, route_id, bus_id, driver_id, conductor_id, time;

        if (getline(ss, date, ',') &&
            getline(ss, route_id, ',') &&
            getline(ss, bus_id, ',') &&
            getline(ss, driver_id, ',') &&
            getline(ss, conductor_id, ',') &&
            getline(ss, time))
        {
            Route_entry route(date, route_id, bus_id, driver_id, conductor_id, time);
            route_list.push_back(route);
        }
    }
    infile.close();
}
void search_route(const string &field, const string &value)
{
    bool found = false;
    for (const auto &route : route_list)
    {
        if ((field == "RouteID" && route.Route_ID == value) ||
            (field == "BusID" && route.Bus_ID == value) ||
            (field == "DriverID" && route.Driver_ID == value) ||
            (field == "Date" && route.date == value)||(field=="ConductorID"&&route.Conductor_ID==value))
        {
            found = true;
            cout << " Route ID: " << route.Route_ID
                 << "\n Bus ID: " << route.Bus_ID
                 << "\n Driver ID: " << route.Driver_ID
                 << "\n Conductor ID: " << route.Conductor_ID
                 << "\n Date: " << route.date
                 << "\n Time: " << route.Time << endl;
        }
    }
    if (!found)
        cout << "No routes found for the given " << field << "!" << endl;
}

int main()
{
    cout<<"Hello"<<endl;
    load_user_data();
    load_route_data();

    cout<<"WELCOME TO APRTC BUS TRACKING AND MANAGEMENT SYSTEMS"<<endl;
    int ch;
    cout<<"PLEASE ENTER ONE OF THE BELOW"<<endl;
    cout<<"1.Login as Depot Manager"<<endl;
    cout<<"2.Login as Office Staff"<<endl;
    cout<<"3.Register to the App"<<endl;
    cin>>ch;
    switch(ch)
    {
    case 3:
        {
            cout<<"Please Enter your Name"<<endl;
            string name;
            cin.ignore();
            getline(cin,name);
            cout<<"Please Enter your Phone Number"<<endl;
            string p_number;
            valid:
            cin>>p_number;
            if(p_number.length()==10 && isnum(p_number)) {}
            else
            {
                cout<<"Enter a Valid Phone Number"<<endl;
                goto valid;
            }
            cout<<"Enter user ID"<<endl;
            string user_id;
            cin>>user_id;
            pass:
            cout<<"Enter Password!"<<endl;
            string password;
            cin>>password;
            cout<<"Enter conformation Password!"<<endl;
            string c_password;
            cin>>c_password;
            if(password==c_password)
            {
                enter_user_data(user_id, password);
            }
            else{
                cout<<"Enter the correct Password"<<endl;
                goto pass;
            }
            break;
        }
    case 2:
        {
            Authentication:
            cout<<"Enter your user ID"<<endl;
            string userid;
            cin>>userid;
            cout<<"Enter the Password"<<endl;
            string p;
            cin>>p;
            bool pwd_flag=false;
            pwd_flag=validate_password(userid,p);
            if (!pwd_flag)
            {
                cout<<"The Entered USERID and Password are not Present!!!!!"<<endl;
                goto Authentication;
            }
            else
                {
                int s;
                cout<<"Select any one of the following"<<endl;
                cout<<"1.Enter new Route"<<endl;
                cout<<"2.edit Route"<<endl;
                cout<<"3.Delete a Route"<<endl;
                cin>>s;
                switch(s)
                {
                case 1:
                    {
                        cout<<"How many new routes do you want to add"<<endl;
                        int n;
                        cin>>n;
                        for(int i=0;i<n;i++)
                        {
                        string new_date,new_routeid,new_busid,new_driverid,new_conductorid,new_time;
                        cout<<"enter the date in the format DD/MM/YYYY: ";
                        cin>>new_date;
                        cout<<"enter the Route ID : ";
                        cin>>new_routeid;
                        cout<<"enter the Bus ID : ";
                        cin>>new_busid;
                        cout<<"enter the Driver ID : ";
                        cin>>new_driverid;
                        cout<<"enter the Conductor ID : ";
                        cin>>new_conductorid;
                        cout<<"enter the time in the format HH:MM : ";
                        cin>>new_time;

                        Route_entry new_obj(new_date,new_routeid,new_busid,new_driverid,new_conductorid,new_time);
                        route_list.push_back(new_obj);
                        save_route_to_file(new_obj);
                        }
                        break;
                    }
                case 2:
                    {
                        cout<<"Enter the Route ID which you want to edit"<<endl;
                        string edit_route;
                        cin>>edit_route;
                        bool found = false;
                        for (auto &route:route_list)
                        {
                            if (route.Route_ID==edit_route)
                            {
                             found = true;
                             cout << "Enter new date (DD/MM/YYYY): ";
                            cin >> route.date;
                            cout << "Enter new Bus ID: ";
                            cin >> route.Bus_ID;
                            cout << "Enter new Driver ID: ";
                            cin >> route.Driver_ID;
                            cout << "Enter new Conductor ID: ";
                            cin >> route.Conductor_ID;
                            cout << "Enter new time (HH:MM): ";
                            cin >> route.Time;
                           ofstream outfile("routes.csv");
                            for (const auto &r : route_list)
                            {
                                outfile << r.date << "," << r.Route_ID << "," << r.Bus_ID << ","
                                 << r.Driver_ID << "," << r.Conductor_ID << "," << r.Time << endl;
                             }
                            outfile.close();
                         cout << "Route updated successfully!" << endl;
                         break;
                             }
                        }
                   if (!found)
                {
                  cout << "Route not found!" << endl;
                }
                break;
                    }

                case 3:
                    {
                        cout << "Enter the Route ID which you want to delete: ";
                        string delete_route;
                        cin >> delete_route;

                        bool found = false;
                        for (auto it = route_list.begin(); it != route_list.end(); ++it)
                        {
                          if (it->Route_ID == delete_route)
                           {
                              found = true;
                              route_list.erase(it);
                              ofstream outfile("routes.csv");
                              for (const auto &r : route_list)
                              {
                                outfile << r.date << "," << r.Route_ID << "," << r.Bus_ID << ","
                                  << r.Driver_ID << "," << r.Conductor_ID << "," << r.Time << endl;
                              }
                              outfile.close();
                            cout << "Route deleted successfully!" << endl;
                             break;
                            }
                        }
                       if (!found)
                       cout << "Route not found!" << endl;
                        break;

                    }
                }
            }
        }
        break;
                case 1:
                    {
                        recheck:
                        cout<<"Enter your user ID"<<endl;
                        string userid;
                        cin>>userid;
                        cout<<"Enter the Password"<<endl;
                        string p;
                        cin>>p;
                        bool pwd_flag=false;
                        pwd_flag=validate_password(userid,p);
                     if (!pwd_flag)
                       {
                         cout<<"The Entered USERID and Password are not Present!!!!!"<<endl;
                          goto recheck;
                        }
                        cout<<"Enter 1 to search using particular element"<<endl;
                        cout<<"Enter 2 to showcase the entire list"<<endl;
                        int d;
                        cin>>d;
                        switch(d)
                        {
                        case 1:
                            {
                                int k;
                                cout<<"enter 1 to search using Route ID"<<endl;
                                cout<<"Enter 2 to search using Driver ID"<<endl;
                                cout<<"Enter 3 to search using Bus ID"<<endl;
                                cout<<"Enter 4 to search using Conductor ID"<<endl;
                                cout<<"Enter 5 to search using date"<<endl;
                                cin>>k;
                                switch(k)
                                {
                                case 1:
                                    {
                                        cout<<"Enter the Route ID"<<endl;
                                        string search_value;
                                        cin>>search_value;
                                        search_route("RouteID", search_value);
                                        break;
                                    }
                                case 2:
                                    {
                                        cout<<"Enter the Driver ID"<<endl;
                                        string search_value;
                                        cin>>search_value;
                                        search_route("DriverID",search_value);
                                        break;
                                    }
                                case 3:
                                    {
                                         cout<<"Enter the Bus ID"<<endl;
                                        string search_value;
                                        cin>>search_value;
                                        search_route("BusID",search_value);
                                        break;
                                    }
                                case 4:
                                    {
                                        cout<<"Enter the Conductor ID"<<endl;
                                        string search_value;
                                        cin>>search_value;
                                        search_route("ConductorID",search_value);
                                        break;
                                    }
                                case 5:
                                    {
                                        cout<<"Enter the Date"<<endl;
                                        string search_value;
                                        cin>>search_value;
                                        search_route("Date",search_value);
                                        break;
                                    }
                                }
                                break;
                            }
                                case 2:
                                   {if (route_list.empty())
                                  {
                                cout << "No routes available!" << endl;
                               break;
                                 }
                          cout << left;
                          cout << setw(12) << "Route ID"<< setw(12) << "Bus ID"<< setw(14) << "Driver ID"<< setw(15) << "Conductor ID"<< setw(12) << "Date"<< setw(8)  << "Time" << endl;
                          cout << string(73, '-') << endl;
                          for (const auto &route : route_list)
                           {
                         cout << setw(12) << route.Route_ID<< setw(12) << route.Bus_ID<< setw(14) << route.Driver_ID<< setw(15) << route.Conductor_ID<< setw(12) << route.date<< setw(8)  << route.Time << endl;
                           }
                        cout << string(73, '-') << endl;
                        }
                          break;
                        }
                    }
                    break;
    }
    return 0;
}