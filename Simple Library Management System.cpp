#include<iostream>
#include<string>
#include<vector>
#include<ctime>
using namespace std;
class Book
{
 public:
       string title;
       string author;
       long long int ISBN;
       bool status;
       string borrower;
       string borrower_name;
       void check_in()
	   {
        status = true;
        borrower = "";
       }
       void check_out (string borrower_name)
	   {
        status = false;
        borrower = borrower_name;
       }
};
class Library
{
 public:
       vector <Book> books;
       void add_book (Book book)
	   {
        books.push_back (book);
       }
       void remove_book (long long int isbn)
	   {
        for (auto it = books.begin (); it != books.end (); ++it)
		    {
             if (it->ISBN == isbn)
			    {
                 books.erase (it);
                 cout<<"\n\t\t\t\tBook Removed Successfully. ";
                 return;
                }
            }
       }
       void display_all_books ()
	   {
        for (const Book& book : books)
		    {
             cout<<"\n\t\t\t\tBook Title: "<<book.title<<endl;
             cout<<"\n\t\t\t\tBook Author: "<<book.author<<endl;
             cout<<"\n\t\t\t\tBook ISBN: "<<book.ISBN<<endl;
             cout<<endl;
            }
       }
       void display_available_books ()
	   {
        for (const Book& book : books)
		    {
             if (book.status == true)
			    {
                 cout<<"\n\t\t\t\tBook Title: "<<book.title<<endl;
                 cout<<"\n\t\t\t\tBook Author: "<<book.author<<endl;
                 cout<<"\n\t\t\t\tBook ISBN: "<<book.ISBN<<endl;
                 cout<<endl;
                }
            }
       }
};
class User
{
 public:
       long int library_card_number;
       vector <Book> borrowed_books;
       void book_borrowed (Book book)
	   {
        borrowed_books.push_back (book);
       }
};
int main()
{
 Library library;
 Book book;
 User user;
 time_t now = time (0);
 string formatted_time = string (ctime (&now));
 long long int isbn;
 int option;
 cout<<"\n\n\n\n\n\t\t\t\t\t\t\tLibrary Management: \n";
 while (true)
	   {
        cout<<endl;        
        cout<<"\n\t\t\t\t1. Add a Book. ";
        cout<<"\n\t\t\t\t2. Remove a Book.";
        cout<<"\n\t\t\t\t3. Find a Book by ISBN. ";
        cout<<"\n\t\t\t\t4. Display All Books. ";
        cout<<"\n\t\t\t\t5. Display Available Books. ";
        cout<<"\n\t\t\t\t6. Book Borrowed by the Person. ";
        cout<<"\n\t\t\t\t7. Book Returned by the Person. ";
        cout<<"\n\t\t\t\t8. Exit. ";
        cout<<"\n\n\t\t\t\t\t\tEnter Your Choice: ";
        cin>>option;
        cout<<endl;
        switch (option)
		       {
                case 1:
				      {
                       system ("cls");
                       cout<<"\n\n\n\n";
					   cout<<"\n\t\t\t\tEnter the Book Title: ";
                       cin.ignore ();
                       getline (cin, book.title);
                       cout<<"\n\t\t\t\tEnter the Book Author's Name: ";
                       getline (cin, book.author);
                       cout<<"\n\t\t\t\tEnter the Book ISBN (13 Digit Code): ";
                       cin>>book.ISBN;
                       book.status = true;
                       library.add_book (book);
                       break;
                      }
                case 2:
				      {
                       system ("cls");
					   cout<<"\n\n\n\n";
					   cout<<"\n\t\t\t\tEnter the Book ISBN (13 Digit Code): ";
                       cin>>isbn;
                       library.remove_book (isbn);
                       break;
                      }
                case 3:
				      {
                       system ("cls");
					   cout<<"\n\n\n\n";
					   cout<<"\n\t\t\t\tEnter the Book ISBN (13 Digit Code): ";
                       cin>>isbn;
                       for (const Book& b : library.books)
					       {
                            if (b.ISBN == isbn)
							   {
                                cout<<"\n\t\t\t\tBook Title: "<<b.title;
                                cout<<"\n\t\t\t\tBook Author: "<<b.author;
                                cout<<"\n\t\t\t\tBook Status: "<<(b.status ? " Available " : " Not Available ")<<endl;
                                break;
                               }
                           }
                       break;
                      }
                case 4:
			          {
                       system ("cls");
					   cout<<"\n\n\n\n";
					   library.display_all_books ();
                       break;
                      }
                case 5:
			          {
                       system ("cls");
                       cout<<"\n\n\n\n";
					   library.display_available_books ();
                       break;
                      }
                case 6:
                      {
                       system ("cls");
                       cout<<"\n\n\n\n";
                       cout<<"\n\t\t\t\tEnter Book ISBN: ";
                       cin>>isbn;
                       for (Book& b : library.books)
                           {
                            if (b.ISBN == isbn)
                               {
                                if (b.status == true)
                                   {
                                    cout<<"\n\t\t\t\tBook Title: "<<b.title;
                                    cout<<"\n\t\t\t\tBook Author: "<<b.author;
									                                    cout<<"\n\t\t\t\tBook Borrower: ";
                                    string borrower;
                                    cin>>borrower;
                                    b.check_out (borrower);
                                    cout<<"\n\t\t\t\tBorrower Library Card Number: ";
                                    cin>>user.library_card_number;
                                    cout<<"\n\t\t\t\tDate & Time: "<<formatted_time;
                                    user.book_borrowed(b);
                                   }
                                else
                                    {
                                     cout<<"\n\n\t\t\t\t\t\tBook is already borrowed by "<<b.borrower<<" on "<<formatted_time<<endl;
                                    }
                                break;
                               }
                           }
                       break;
                      } 
                case 7:
                      {
                       system ("cls");
                       cout<<"\n\n\n\n";
                       cout<<"\n\t\t\t\tEnter Library Card Number: ";
                       cin>>user.library_card_number;
                       cout<<"\n\t\t\t\tBorrower's Name: ";
                       string borrower;
                       cin>>borrower;
                       cout<<"\n\t\t\t\tEnter Book ISBN: ";
                       cin>>isbn;
                       for (Book& b : library.books)
                           {
                            if (b.ISBN == isbn)
                               {
                                if (b.status == false)
                                   {
                                    cout<<"\n\t\t\t\tBook Title: "<<b.title;
                                    cout<<"\n\t\t\t\tBook Author: "<<b.author;
                                    b.check_in();
                                    cout<<"\n\t\t\t\tBook returned successfully."<<endl;
                                   }
                                else
                                    {
                                     cout<<"\n\n\t\t\t\t\t\tBook is not borrowed. "<<endl;
                                    }
                                break;
                               }
                           }
                       break;
                      }
                case 8:
				      {
                       system ("cls");
                       cout<<"\n\n\n\n";
					   cout<<"\n\n\t\t\t\t\t\tEXITING ... ";
                       return 0;
                      }
                default:
                       system ("cls");
					   cout<<"\n\n\t\t\t\t\t\tERROR ... ";
               }
       }
 return 0;
}