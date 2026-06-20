#include <iostream>
#include <string>
#define MAX 20

class Insertion{
    public:
        int compare (const std::string& a, const std::string& b);
        void InsertionSort(std::string arr[], int n);
        bool isGreater(const std::string& a, const std::string& b);
        int Search(std::string arr[],int n, const std::string& target);
};

class Program{
    private:
        std::string Books[MAX]; 
        char choice;
        bool running = true;
        Insertion insert;
        int n = 0; 

    public:
        Program();
        void Start();
        void Display();
        void SearchBooks();
        void AddBooks();
        void RemoveBooks();
};

int main(){
    Program app;
    app.Start();
    return 0;
}

Program::Program(){
    std::string StoredBooks[] =  {"The Lord of the rings","Harry Potter", "The Hobbit","IT","The Shining"};
    n = sizeof(StoredBooks) / sizeof(StoredBooks[0]);
    for (int i = 0; i < n; i++){
        Books[i] = StoredBooks[i];
    }
}   

void Program::Start(){
    while (running){
        std::cout << "\t\t\t===== Welcome to the Library =====\t\t\t" << std::endl;
        std::cout << "D.Display  books" << std::endl;
        std::cout << "S.Search books" << std::endl;
        std::cout << "A.Add books" << std::endl;
        std::cout << "R.Remove books" << std::endl;
        std::cout << "Q.quit" << std::endl;
        std::cout << "Select a choice: ";
        std::cin >> choice;

        switch (choice)
        {
        case 'D':
        case 'd':
            Display();
            break;
        case 'Q':
        case 'q':
            running = false;
            break;
        case 'S':
        case 's':
            SearchBooks();
            break;
        case 'A':
        case 'a':
            AddBooks();
            break;
        case 'R':
        case 'r':
            RemoveBooks();
            break;
        default:
            std::cout << "Please select  a correct choice\n";
            break;
        }
    }
}

void Program::Display(){
    insert.InsertionSort(Books,n);
    char input;
    bool run = true;
    std::cout << "\t\t\tIn Alphabetical Order\t\t\t" << std::endl;
    while (run){
    for (int i =0; i < n; i++){
        std::cout << Books[i] << std::endl;
    }
    std::cout << std::endl;
    std::cout << "B: Get Back" << std::endl;
    std::cout << ":";
    std::cin >>  input;
    switch(input){
        case 'B':
        case 'b':
            run = false;
            break;
        default:
            std::cout << "Wrong choice\n";
    }
}
}




int Insertion::compare(const std::string& a, const std::string& b){
    size_t i = 0;
    while (i < a.size() && i < b.size()){
        if (a[i] != b[i]) return (a[i] < b[i]) ? -1 : 1;
        i++;
    }
    if (a.size() == b.size()) {return 0;}
    return (a.size() < b.size()) ? -1 : 1;
}

void Insertion::InsertionSort(std::string arr[], int n){
                for (int i=1; i< n; i++){
                std::string key = arr[i];
                int j = i - 1;
                    while (j >= 0 && isGreater(arr[j],key)){
                        arr[j + 1] = arr[j];
                        j--;
            }
                    arr[j+1] = key; 
                }
        }

bool Insertion::isGreater(const std::string& a, const std::string& b){
            size_t  i=0;
            while(i < a.size() && i < b.size()){
                if (a[i] != b[i]) return a[i] > b[i];
                i++;
            }
            return a.size() > b.size();
}

int Insertion::Search(std::string arr[], int n, const std::string& target){
    int low = 0, high = n - 1;
    while (low <= high){
        int mid = low + (high - low) / 2;
        int c = compare(arr[mid], target);
        if (c == 0) return mid;        
        if (c < 0) low = mid + 1;      
        else       high = mid - 1;     
    }
    return -1;
}

void Program::SearchBooks(){
    insert.InsertionSort(Books,n);
    std::cin.ignore();
    std::string target;
    std::cout << "Enter the exact title: ";
    std::getline(std::cin, target);    
    int idx = insert.Search(Books, n, target);
    if (idx != -1){
        std::cout << "Found \"" << target << "\" at index " << idx << "\n";
    }
    else{
        std::cout << "\"" << target << "\" is not in the library\n";
    }
}

void Program::AddBooks(){
    if (n >= MAX){
        std::cout << "Library is full!!\n";
        return;
    }
    std::cin.ignore();
    std::string title;

    std::cout << "Enter a title: ";
    std::getline(std::cin, title);

    Books[n] = title;
    n++;
}

void Program::RemoveBooks(){
    insert.InsertionSort(Books,n);
     if (n <= 0){
        std::cout << "Library is empty!!\n";
        return;
     }
     std::cin.ignore();
     std::string title;
     std::cout << "Enter a title that you want to remove: ";
     std::getline(std::cin,title);
     int idx = insert.Search(Books,n,title);
     if (idx == -1){
        std::cout << title << " is not in the library";
        return;
     }
     for (int i=idx; i < n-1; i++){
        Books[i] = Books[i+1];
     }
     n--;
     std::cout << "Removed " << title << " in the library\n";
}
