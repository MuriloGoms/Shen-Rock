#include <iostream>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <stack>

class Book{
    public:

    std::string book_name;
    bool borrowed;
    int id;

    //Constructor
    Book(std::string bn = "", int ID = 0){
        book_name = bn;
        borrowed = false;
        id = ID;
    }

};

//Functions from library
    void registerBook(std::unordered_map<int, Book>& library){
        std::string name;
        int id;
        std::cout << "Enter the book name: ";
        std::getline(std::cin, name);
        std::cout << "Enter the ID: ";
        std::cin >> id;
        std::cout << "Book successfully added!\n";

        library[id] = Book(name, id);
    }
    void bookList(std::unordered_map<int, Book>& library){
        for(const auto& par : library){
            std::cout << "\n======== SHEN ROCK ========\n";
            std::cout << "ID: " << par.first << "\nBook: " << par.second.book_name << std::endl;
            std::cout << "======================";
        }
    }
    void findBook(std::unordered_map<int, Book>& library){
        int id;
        std::cout << "Enter the ID of the book you want search: ";
        std::cin >> id;

        for(const auto& par : library){
            if(library.count(id)){
                std::cout << "Book found: " << library[id].book_name << std::endl;
            } 
            else{
                std::cout << "The book was not fouded";
            }
        }
    }
    void lend(std::unordered_map<int, Book>& library){
        int id;
        std::cout << "Enter the book ID: ";
        std::cin >> id;

        auto it = library.find(id);
        if(it != library.end()){
            if(!it->second.borrowed){
                it->second.borrowed = true;
                std::cout << "Book " << it->second.book_name << " successfull borrowed! \n";
            }
            else{
                std::cout << "That book is borrowed. \n";
            }
        }
        else{
            std::cout << "The book was not founded!.\n";
        }
    }
    void returnBook(std::unordered_map<int, Book>& library, std::stack<int>& historic){
        int id;
        std::cout << "Which ID of your book? ";
        std::cin >> id;
        auto it = library.find(id);
        if(it != library.end()){
            if(it->second.borrowed){
                std::cout << "The book was returned for the library.\n";
                historic.push(id);
            }
            else{
                std::cout << "The ID is wrong.\n";
            }
        }
        else {
            std::cout << "The book was not founded.\n";
        }
    }
    void showOptions(std::unordered_map<int, Book>& library, std::stack<int>& historic){
        int options;
        std::cout << "\n========== Shen Rock ===========\n";
        std::cout << "1 - Register a book\n";
        std::cout << "2 - Book List\n";
        std::cout << "3 - Find a book\n";
        std::cout << "4 - Lend a book\n";
        std::cout << "5 - Return a book\n";
        std::cout << "6 - Close\n";
        std::cout << "Choose one: "; 
        std::cin >> options;
        std::cin.ignore();

        switch(options){
            case 1:
                registerBook(library);
                break;

            case 2:
                bookList(library);
                break;

            case 3:
                findBook(library);
                break;

            case 4:
                lend(library);
                break;

            case 5:
                returnBook(library, historic);
                break;

            case 6:
                std::cout << "Finishing the program...\n";
                exit(0);

            default:
                std::cout << "Invalid Option!\n";
        }
    }

int main(){
    std::unordered_map<int, Book> library;
    std::stack<int> historic;
    
    while(true){
        showOptions(library, historic);
    }

    return 0;
}

//Finalizado