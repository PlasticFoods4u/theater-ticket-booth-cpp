#include <iostream>
#include <time.h>
#include <cstdlib>
#include <cctype>
#include <string>
using namespace std;

void print_arr(string arr[], int size);
void billing (int actual_group , int kids_5 , int old , int adults, int& price, string seat[]);
void print_2d_arr (string arr[][10]);
void cin_guard (int &value);

int main()
{   
    bool group_invalid;
    int Group_size , old , kids_5 , adults ;
    cout << "hello and welcome to the automated ticket booth.\n";
    
    cout << "\nfirst tell us your group size\n"; //asks for input
    do
    {
        cout << "Group size: ";  //place for input
        cin_guard(Group_size);   
        if(Group_size <= 0)
        {
            cout << "Group size has to be a positive number and not 0\n";
        }
    }      
    while(Group_size <=0 ); // evey 'do while' is just to counter bad input

    
    cout << "\ngreat! \nHow many seniors (above the age 65 \n"; //asks for input
    do
    {
        cout << "seniors : ";
        cin_guard(old);  // asking for number of ppl above 65
    }
    while(old > Group_size || old < 0); 
    
    int group_m_old = Group_size - old; //calculates the number of spots left 
    
    cout <<  "\nHow many kids below 5 years old \n"; //asks for input
    do
    {
        cout << "Kids: "; //place for input
        cin_guard(kids_5);
    }
    while(kids_5 > group_m_old || kids_5 < 0); // input must meet the criteria 
    
    int group_m_old_m_kids = group_m_old - kids_5; //calculates the number of spots left (m stands for minus - )
    
    cout << "\nHow many adults?\n";
    do
    {
        cout << "Adults : ";
        cin_guard(adults);
    }
    while(adults > group_m_old_m_kids || adults < 0);
    
   int actual_group = kids_5 + adults + old ;
   cout << "\n\nso far its "<< actual_group << " individuals" <<endl<<endl; // informs the user of the the number of individuals
   
   // this here just calculates the price
   int price = kids_5 *0 + old *10 + adults *20;
   
   /*seat*/
   string seat_place[actual_group];
   int count{0};
   
       string seat_id;
           
           const char row_MAP[5]{'A','B','C','D','E'};
           char row ;// Row labels shown on the left (0->A ... 4->E), 'row' stores user's chosen row letter
           int column{0}; // 'column' stores user's chosen seat number (0-9)
           const int rows{5}, columns{10}; // Grid size: 5 rows (A-E), 10 seats per row (0-9)
   
           // 2D seat map: stores "[ ] " (free), "[X] " (taken), or "[Y] "(taken by the user) in memory so it stays updated
           string seats[rows][columns] =  {{"[ ] " , "[ ] " , "[ ] " , "[ ] ", "[ ] ", "[ ] " , "[ ] " , "[ ] " , "[ ] ", "[ ] "},
                                           {"[ ] " , "[ ] " , "[ ] " , "[ ] ", "[ ] ", "[ ] " , "[ ] " , "[ ] " , "[ ] ", "[ ] "},
                                           {"[ ] " , "[ ] " , "[ ] " , "[ ] ", "[ ] ", "[ ] " , "[ ] " , "[ ] " , "[ ] ", "[ ] "},
                                           {"[ ] " , "[ ] " , "[ ] " , "[ ] ", "[ ] ", "[ ] " , "[ ] " , "[ ] " , "[ ] ", "[ ] "},
                                           {"[ ] " , "[ ] " , "[ ] " , "[ ] ", "[ ] ", "[ ] " , "[ ] " , "[ ] " , "[ ] ", "[ ] "}}; 
           
           int taken_chance[5] = {20, 33, 45, 65, 76}; // Higher chance toward back rows (index 4) so back seats fill up more often
           
           srand(time(0)); // Seed random generator once using current time
           
                   cout << "\t           SCREEN\n" <<
                   " ||||||||||||||||||||||||||||||||||||||||\n" <<  // Print theater screen header
                   " /\\/\\/\\/\\/\\/\\/\\/\\/\\/\\/\\/\\/\\/\\/\\/\\/\\/\\/\\/\\\n\n";    
               
               for(int i = 0 ; i < 5; i++)
               {                       // Outer loop = rows (0..4), inner loop = columns (0..9): randomize and save seat state
                   cout << row_MAP[i]<<" ";
                   for(int j = 0; j < 10; j++)
                   {
                       bool is_taken = (rand() % 100) < taken_chance[i];
                       seats[i][j] = (is_taken)? "[x] " : "[ ] ";
                       cout << seats[i][j] ;
                   }
                   cout << endl;
               }           // Column numbers footer
               cout << "&  0   1   2   3   4   5   6   7   8   9 \n"  ;
   
               do
               {
                   
                   
                   cout << "Which seat would you like to pick? e.g.(\"A1\")\n seat: ";
                   int row_id;
                   bool invalid;
                   do
                    {
                        // Reset flag each attempt so a previous error doesn't trap the loop
                        invalid=false;
                        cin >> seat_id;
// Guard length first so seat_id[1] never reads past the end on 1-char input
                        if(seat_id.size()<2)
                        {
                        invalid = true;
                        cout << "enter the full seat code... ";
                        cout<< "\nseat: ";
                        }
                            else
                            {
// Convert 'A'-'E' to 0-4 and char digit '0'-'9' to int 0-9 using ASCII offsets
                                row_id = toupper(seat_id[0]) - 'A'; 
                                column = seat_id[1]-48;

                                if(row_id >= 5 || row_id <= -1 || column >=10 || column <=-1)
                                {
                                invalid = true;
                                cout<< "please choose a valid seat on the grid.";
                                cout<< "\nseat: ";
                                }
// Only check seat state after row_id and column are proven in-bounds (0-4, 0-9)
                                else if(seats[row_id][column] == "[x] ")
                                {
                                invalid = true;
                                cout<< "That seat is taken, please choose another one.";
                                cout<< "\nseat: ";
                                }
                                else if(seats[row_id][column] == "[Y] ")
                                {
                                invalid = true;
                                cout<< "You already picked this seat.";
                                cout<< "\nseat: ";
                            }      
                            }
                   }
                   while(invalid);
                   
                   seats[row_id][column] = "[Y] ";
                   
                   // Reprint saved 2D grid without calling rand() again so "[X] " and "[Y] " stay put
                   cout << "heres your updated map.. Y means that seat is yours\n";
                   print_2d_arr(seats);
                   seat_place[count] = seat_id;
                   count++;
                }while(count != actual_group);
        
    //  bill area
        billing(actual_group, kids_5, old, adults, price, seat_place);


}   

void billing (int actual_group , int kids_5 , int old , int adults , int&price, string seats[])
{
    cout << "\n\n        ###your bill###\n\n";
    // Only print kids/seniors lines when > 0 to keep the receipt clean
    if(adults !=0 && old !=0 || adults != 0 && kids_5 !=0 || kids_5 !=0 && old !=0)
    cout << "total people: "<< actual_group <<endl;
    if(kids_5 != 0)
    cout << "[kid are free] kids: "<< kids_5 <<endl; 
    if(old !=0)
    cout << "[10$ each]     seniors: " << old <<endl ;
    if(adults !=0)
    cout << "[20$ each]     adults: " << adults <<endl;
    cout << "seats chosen:   "; print_arr(seats, actual_group);
    cout << "\ntotal price:   "<< price << " $";

    
}
void print_arr(string arr[], int size)
{
    for(int i=0; i<size; i++)
    {
        cout << arr[i] << " ";
    }
}
// Reprint saved grid instead of re-running rand(), keeping [x] and [Y] in place
void print_2d_arr (string arr[][10])
{
    char row_MAP[5]{'A','B','C','D','E'};
     for(int i = 0 ; i < 5; i++)
            {
                cout << row_MAP[i]<<" ";
                for(int j = 0; j < 10; j++)
                {
                    cout << arr[i][j] ;
                }
                cout << endl;
            }
            cout << "&  0   1   2   3   4   5   6   7   8   9 \n"  ;
}
// Clears cin failbit and discards bad input so non-numbers don't cause an infinite loop
    void cin_guard (int &value)
{
    while(true)
    {                                  
        if(!(cin >> value))
            {                          
                cout << "please enter a valid number...\n";
                cin.clear();  
                cin.ignore(1000, '\n'); 
                continue;
            }
             else
             break;
    }
}
