#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
    #include <mmsystem.h>
    #pragma comment(lib, "winmm.lib")
#else
    #include <termios.h>
    #include <unistd.h>
    #include <fcntl.h>
#endif

using namespace std;

// Constants
const int MAX_USERS = 10;
const int BOARD_SIZE = 25;
const string NUMBERS = " 1234567890";
const string ALPHABETS = "qwertyuiopasdfghjklzxcvbnm _-QWERTYUIOPASDFGHJKLZXCVBNM";

// Structure to hold user data
struct User {
    string username;
    string password;
    string role;
};

// Cross-platform function declarations
void gotoxy(int x, int y);
void pauseGame();
int getch();
void playSound(const string& soundFile);

// Function declarations
bool signupValidity(const string& name, const string& password, vector<User>& users);
bool signin(const string& name, const string& password, const vector<User>& users);
string menu(int x, int y);
bool isAlphabet(const string& word);
bool isNumerical(const string& password);
void line();
void header();
void minesweeperHeader();
void youLose();
void youWin();
void instructionsHeader(int x, int y);
void instructions(int x, int y);
int gameMenu(int x, int y);
void hint(int x, int y);
void hintHeader(int x, int y);
void box();
void totalTriesMoved(int moveCount);

// Game variables
int SIDE = 0;
int MINES = 0;
char realBoard[BOARD_SIZE][BOARD_SIZE];
char displayBoard[BOARD_SIZE][BOARD_SIZE];

// Initialize boards
void initializeBoards() {
    for (int i = 0; i < SIDE; i++) {
        for (int j = 0; j < SIDE; j++) {
            realBoard[i][j] = '-';
            displayBoard[i][j] = '-';
        }
    }
}

// Print board
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    cout << "   ";
    for (int i = 0; i < SIDE; i++) {
        cout << i << " ";
    }
    cout << endl;

    for (int i = 0; i < SIDE; i++) {
        cout << i << "  ";
        for (int j = 0; j < SIDE; j++) {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
}

// Place mines randomly
void placeMines() {
    int count = 0;
    while (count < MINES) {
        int randomRow = rand() % SIDE;
        int randomCol = rand() % SIDE;
        if (realBoard[randomRow][randomCol] != '*') {
            realBoard[randomRow][randomCol] = '*';
            count++;
        }
    }
}

// Count adjacent mines
int countAdjacentMines(int row, int col) {
    int count = 0;
    int dx[] = { -1, -1, -1, 0, 0, 1, 1, 1 };
    int dy[] = { -1, 0, 1, -1, 1, -1, 0, 1 };

    for (int i = 0; i < 8; i++) {
        int newRow = row + dx[i];
        int newCol = col + dy[i];
        if (newRow >= 0 && newRow < SIDE && newCol >= 0 && newCol < SIDE && realBoard[newRow][newCol] == '*') {
            count++;
        }
    }
    return count;
}

// Make a move (iterative version to avoid stack overflow)
void revealCell(int row, int col) {
    if (displayBoard[row][col] != '-') return;
    
    int mineCount = countAdjacentMines(row, col);
    displayBoard[row][col] = mineCount + '0';
    
    if (mineCount == 0) {
        int dx[] = { -1, -1, -1, 0, 0, 1, 1, 1 };
        int dy[] = { -1, 0, 1, -1, 1, -1, 0, 1 };
        for (int i = 0; i < 8; i++) {
            int newRow = row + dx[i];
            int newCol = col + dy[i];
            if (newRow >= 0 && newRow < SIDE && newCol >= 0 && newCol < SIDE && displayBoard[newRow][newCol] == '-') {
                revealCell(newRow, newCol);
            }
        }
    }
}

bool makeMove(int row, int col) {
    if (realBoard[row][col] == '*') {
        playSound("bomb_blast.wav");
        return false;
    }
    
    revealCell(row, col);
    return true;
}

// Save board to file
void saveBoardToFile(const char* filename = "file.txt") {
    ofstream file(filename);
    if (file.is_open()) {
        for (int i = 0; i < SIDE; i++) {
            for (int j = 0; j < SIDE; j++) {
                file << displayBoard[i][j] << " ";
            }
            file << endl;
        }
        file.close();
        cout << "Board saved to file: " << filename << endl;
        pause();
    } else {
        cout << "Error saving to file!" << endl;
    }
}

// Select difficulty
void selectDifficulty() {
    cout << "Enter the difficulty level (0 - Beginner, 1 - Intermediate, 2 - Advanced): ";
    int level;
    cin >> level;

    switch(level) {
        case 0: SIDE = 9; MINES = 10; break;
        case 1: SIDE = 16; MINES = 40; break;
        case 2: SIDE = 24; MINES = 99; break;
        default: 
            cout << "Invalid choice! Defaulting to Beginner level." << endl;
            SIDE = 9; MINES = 10;
    }
}

// Play game
void playGame() {
    bool gameOver = false;
    int movesLeft = SIDE * SIDE - MINES;
    int moveCount = 0;

    while (!gameOver && movesLeft > 0) {
        system("cls");
        minesweeperHeader();
        box();
        gotoxy(5, 15);
        cout << "movesleft: " << movesLeft << endl;
        printBoard(displayBoard);
        
        int row, col;
        cout << "Enter your move (row and column): ";
        cin >> row >> col;
        
        if (row < 0 || row >= SIDE || col < 0 || col >= SIDE) {
            cout << "Invalid move! Try again." << endl;
            pause();
            continue;
        }

        if (displayBoard[row][col] != '-') {
            cout << "Cell already revealed! Try again." << endl;
            pause();
            continue;
        }

        if (!makeMove(row, col)) {
            gameOver = true;
            cout << "\033[35mYou hit a mine! Game Over.\033[0m" << endl;
            printBoard(realBoard);
            pause();
            totalTriesMoved(moveCount);
            youLose();
            pause();
        } else {
            movesLeft--;
            moveCount++;
            if (movesLeft == 0) {
                youWin();
                pause();
            }
        }
    }
}

int main() {
    int x = 1, y = 1;
    vector<User> users;
    string loginChoice;
    
    srand(time(0));
    
    while (loginChoice != "3") {
        system("cls");
        loginChoice = menu(x, y);
        
        if (loginChoice == "1") {
            system("cls");
            line();
            
            string name, password;
            cout << "\033[32m\n\nEnter your name: \033[0m";
            cin.ignore();
            
            bool validInput = false;
            while (!validInput) {
                getline(cin, name);
                if (isAlphabet(name)) {
                    validInput = true;
                } else {
                    cout << "Invalid!" << endl;
                    pause();
                    line();
                    cout << "\033[32m\n\nEnter your name: \033[0m";
                }
            }
            
            cout << "\033[32mEnter your password (numbers only): \033[0m";
            validInput = false;
            while (!validInput) {
                getline(cin, password);
                if (isNumerical(password)) {
                    validInput = true;
                } else {
                    cout << "Invalid pattern entered! Please enter password in numbers: " << endl;
                    pause();
                    line();
                    cout << "\033[32mEnter your password (numbers only): \033[0m";
                }
            }
            
            if (signupValidity(name, password, users)) {
                cout << "Signed up successfully." << endl;
                pause();
            } else {
                cout << "\033[31mAlready registered or invalid input." << endl;
                getch();
            }
        }
        else if (loginChoice == "2") {
            system("cls");
            line();
            
            string name, password;
            cout << "\033[32mEnter your name: \033[0m";
            cin.ignore();
            getline(cin, name);
            cout << "\033[32mYour password: \033[0m";
            cin >> password;
            
            if (signin(name, password, users)) {
                header();
                pause();
                system("cls");
                minesweeperHeader();
                
                int gameChoice = gameMenu(x, y);
                while (gameChoice != 5) {
                    switch(gameChoice) {
                        case 1:
                            system("cls");
                            box();
                            minesweeperHeader();
                            selectDifficulty();
                            initializeBoards();
                            placeMines();
                            playGame();
                            saveBoardToFile("minesweeper_board.txt");
                            return 0;
                        case 2:
                            system("cls");
                            instructionsHeader(x, y);
                            instructions(x, y);
                            getch();
                            system("cls");
                            minesweeperHeader();
                            gameChoice = gameMenu(x, y);
                            break;
                        case 3:
                            system("cls");
                            cout << "Highest score feature coming soon!" << endl;
                            pause();
                            system("cls");
                            minesweeperHeader();
                            gameChoice = gameMenu(x, y);
                            break;
                        case 4:
                            system("cls");
                            hintHeader(x, y);
                            hint(x, y);
                            pause();
                            system("cls");
                            gameChoice = gameMenu(x, y);
                            break;
                        case 5:
                            break;
                        default:
                            gameChoice = gameMenu(x, y);
                            break;
                    }
                }
            } else {
                cout << "Invalid credentials entered." << endl;
                cout << "\033[31mTRY AGAIN :(\033[0m";
                pause();
            }
        }
        else if (loginChoice == "3") {
            break;
        }
    }
    return 0;
}

// Sign up validation
bool signupValidity(const string& name, const string& password, vector<User>& users) {
    for (const auto& user : users) {
        if (user.username == name) {
            cout << "User already exists." << endl;
            pause();
            return false;
        }
    }
    
    if (users.size() < MAX_USERS && isAlphabet(name) && isNumerical(password)) {
        User newUser;
        newUser.username = name;
        newUser.password = password;
        newUser.role = "";
        users.push_back(newUser);
        return true;
    }
    return false;
}

// Sign in
bool signin(const string& name, const string& password, const vector<User>& users) {
    for (const auto& user : users) {
        if (user.username == name && user.password == password) {
            return true;
        }
    }
    pause();
    return false;
}

// Menu display
string menu(int x, int y) {
    string option;
    gotoxy(x + 30, y + 7);
    cout << "         _____________________________________________" << endl;
    gotoxy(x + 30, y + 8);
    cout << "\033[33m          1. SignUp to get your Credentials" << endl;
    gotoxy(x + 30, y + 9);
    cout << "          2. SignIn with your Credentials" << endl;
    gotoxy(x + 30, y + 10);
    cout << "          3. Exit the game.\033[0m" << endl << endl;
    gotoxy(x + 30, y + 12);
    cout << "\033[36m             Enter your option:  \033[0m";
    cin >> option;
    return option;
}

// Alphabet validation
bool isAlphabet(const string& word) {
    for (char ch : word) {
        bool isValid = false;
        for (char alpha : ALPHABETS) {
            if (ch == alpha) {
                isValid = true;
                break;
            }
        }
        if (!isValid) return false;
    }
    return true;
}

// Numerical validation
bool isNumerical(const string& password) {
    for (char ch : password) {
        bool isValid = false;
        for (int i = 0; i < 10; i++) {
            if (ch == NUMBERS[i]) {
                isValid = true;
                break;
            }
        }
        if (!isValid) return false;
    }
    return true;
}

// Cross-platform gotoxy implementation
#ifdef _WIN32
void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

int getch() {
    return _getch();
}

void playSound(const string& soundFile) {
    PlaySound(TEXT(soundFile.c_str()), NULL, SND_FILENAME | SND_ASYNC);
}
#else
void gotoxy(int x, int y) {
    cout << "\033[" << y << ";" << x << "H";
}

int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void playSound(const string& soundFile) {
    // On Linux/Mac, you could use system("aplay " + soundFile) or similar
    // For now, just ignore sound on non-Windows platforms
    cout << "\007"; // Beep as fallback
}
#endif

void pauseGame() {
    cout << "\033[34mPress space to continue. \033[0m" << endl;
    getCharacter();
}

int getCharacter() {
#ifdef _WIN32
    return _getch();
#else
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
#endif
}

void line() {
    cout << "--------------------------------------" << endl;
}

void header() {
    cout << "               _                            _                    _                                                   \n";
    cout << "              | |                          | |                  (_)                                                  \n";
    cout << " __      _____| | ___ ___  _ __ ___   ___  | |_ ___    _ __ ___  _ _ __   ___  _____      _____  ___ _ __   ___ _ __ \n";
    cout << " \\ \\ /\\ / / _ \\ |/ __/ _ \\| '_ ` _ \\ / _ \\ | __/ _ \\  | '_ ` _ \\| | '_ \\ / _ \\/ __\\ \\ /\\ / / _ \\/ _ \\ '_ \\ / _ \\ '__|\n";
    cout << "  \\ V  V /  __/ | (_| (_) | | | | | |  __/ | || (_) | | | | | | | | | | |  __/\\__ \\\\ V  V /  __/  __/ |_) |  __/ |   \n";
    cout << "   \\_/\\_/ \\___|_|\\___\\___/|_| |_| |_|\\___|  \\__\\___/  |_| |_| |_|_|_| |_|\\___||___/ \\_/\\_/ \\___|\\___| .__/ \\___|_|   \n";
    cout << "                                                                                                    | |              \n";
    cout << "                                                                                                    |_|              \n";
}

void minesweeperHeader() {
    gotoxy(25, 5);
    cout << ".___  ___.  __  .__   __.  _______     _______.____    __    ____  _______  _______ .______    _______ .______      \n";
    gotoxy(25, 6);
    cout << "|   \\/   | |  | |  \\ |  | |   ____|   /       |\\   \\  /  \\  /   / |   ____||   ____||   _  \\  |   ____||   _  \\     \n";
    gotoxy(25, 7);
    cout << "|  \\  /  | |  | |   \\|  | |  |__     |   (----` \\   \\/    \\/   /  |  |__   |  |__   |  |_)  | |  |__   |  |_)  |    \n";
    gotoxy(25, 8);
    cout << "|  |\\/|  | |  | |  . `  | |   __|     \\   \\      \\            /   |   __|  |   __|  |   ___/  |   __|  |      /     \n";
    gotoxy(25, 9);
    cout << "|  |  |  | |  | |  |\\   | |  |____.----)   |      \\    /\\    /    |  |____ |  |____ |  |      |  |____ |  |\\  \\----.\n";
    gotoxy(25, 10);
    cout << "|__|  |__| |__| |__| \\__| |_______|_______/        \\__/  \\__/     |_______||_______|| _|      |_______|| _| `._____| \n";
    gotoxy(25, 11);
    cout << "                                                                                                                     \n";
}

void youWin() {
    gotoxy(2, 8);
    cout << "#########################################################################################################################################################\n";
    gotoxy(2, 9);
    cout << "#                                                                                                                                                        \n";
    gotoxy(2, 10);
    cout << "#YYYYYYY       YYYYYYY     OOOOOOOOO     UUUUUUUU     UUUUUUUU     WWWWWWWW                           WWWWWWWW     OOOOOOOOO     NNNNNNNN        NNNNNNNN\n";
    gotoxy(2, 11);
    cout << "#Y:::::Y       Y:::::Y   OO:::::::::OO   U::::::U     U::::::U     W::::::W                           W::::::W   OO:::::::::OO   N:::::::N       N::::::N\n";
    gotoxy(2, 12);
    cout << "#Y:::::Y       Y:::::Y OO:::::::::::::OO U::::::U     U::::::U     W::::::W                           W::::::W OO:::::::::::::OO N::::::::N      N::::::N\n";
    gotoxy(2, 13);
    cout << "#Y::::::Y     Y::::::YO:::::::OOO:::::::OUU:::::U     U:::::UU     W::::::W                           W::::::WO:::::::OOO:::::::ON:::::::::N     N::::::N\n";
    gotoxy(2, 14);
    cout << "#YYY:::::Y   Y:::::YYYO::::::O   O::::::O U:::::U     U:::::U       W:::::W           WWWWW           W:::::W O::::::O   O::::::ON::::::::::N    N::::::N\n";
    gotoxy(2, 15);
    cout << "#   Y:::::Y Y:::::Y   O:::::O     O:::::O U:::::D     D:::::U        W:::::W         W:::::W         W:::::W  O:::::O     O:::::ON:::::::::::N   N::::::N\n";
    gotoxy(2, 16);
    cout << "#    Y:::::Y:::::Y    O:::::O     O:::::O U:::::D     D:::::U         W:::::W       W:::::::W       W:::::W   O:::::O     O:::::ON:::::::N::::N  N::::::N\n";
    gotoxy(2, 17);
    cout << "#     Y:::::::::Y     O:::::O     O:::::O U:::::D     D:::::U          W:::::W     W:::::::::W     W:::::W    O:::::O     O:::::ON::::::N N::::N N::::::N\n";
    gotoxy(2, 18);
    cout << "#      Y:::::::Y      O:::::O     O:::::O U:::::D     D:::::U           W:::::W   W:::::W:::::W   W:::::W     O:::::O     O:::::ON::::::N  N::::N:::::::N\n";
    gotoxy(2, 19);
    cout << "#       Y:::::Y       O:::::O     O:::::O U:::::D     D:::::U            W:::::W W:::::W W:::::W W:::::W      O:::::O     O:::::ON::::::N   N:::::::::::N\n";
    gotoxy(2, 20);
    cout << "#       Y:::::Y       O:::::O     O:::::O U:::::D     D:::::U             W:::::W:::::W   W:::::W:::::W       O:::::O     O:::::ON::::::N    N::::::::::N\n";
    gotoxy(2, 21);
    cout << "#       Y:::::Y       O::::::O   O::::::O U::::::U   U::::::U              W:::::::::W     W:::::::::W        O::::::O   O::::::ON::::::N     N:::::::::N\n";
    gotoxy(2, 22);
    cout << "#       Y:::::Y       O:::::::OOO:::::::O U:::::::UUU:::::::U               W:::::::W       W:::::::W         O:::::::OOO:::::::ON::::::N      N::::::::N\n";
    gotoxy(2, 23);
    cout << "#    YYYY:::::YYYY     OO:::::::::::::OO   UU:::::::::::::UU                 W:::::W         W:::::W           OO:::::::::::::OO N::::::N       N:::::::N\n";
    gotoxy(2, 24);
    cout << "#    Y:::::::::::Y       OO:::::::::OO       UU:::::::::UU                    W:::W           W:::W              OO:::::::::OO   N::::::N        N::::::N\n";
    gotoxy(2, 25);
    cout << "#    YYYYYYYYYYYYY         OOOOOOOOO           UUUUUUUUU                       WWW             WWW                 OOOOOOOOO     NNNNNNNN         NNNNNNN\n";
    gotoxy(2, 26);
    cout << "#                                                                                                                                                        \n";
    gotoxy(2, 27);
    cout << "#########################################################################################################################################################\n";
}

void youLose() {
    gotoxy(2, 8);
    cout << "\033[34mYYYYYYY       YYYYYYY     OOOOOOOOO     UUUUUUUU     UUUUUUUU          LLLLLLLLLLL                  OOOOOOOOO        SSSSSSSSSSSSSSS EEEEEEEEEEEEEEEEEEEEEE\n";
    gotoxy(2, 9);
    cout << "Y:::::Y       Y:::::Y   OO:::::::::OO   U::::::U     U::::::U          L:::::::::L                OO:::::::::OO    SS:::::::::::::::SE::::::::::::::::::::E\n";
    gotoxy(2, 10);
    cout << "Y:::::Y       Y:::::Y OO:::::::::::::OO U::::::U     U::::::U          L:::::::::L              OO:::::::::::::OO S:::::SSSSSS::::::SE::::::::::::::::::::E\n";
    gotoxy(2, 11);
    cout << "Y::::::Y     Y::::::YO:::::::OOO:::::::OUU:::::U     U:::::UU          LL:::::::LL             O:::::::OOO:::::::OS:::::S     SSSSSSSEE::::::EEEEEEEEE::::E\n";
    gotoxy(2, 12);
    cout << "YYY:::::Y   Y:::::YYYO::::::O   O::::::O U:::::U     U:::::U             L:::::L               O::::::O   O::::::OS:::::S              E:::::E       EEEEEE\n";
    gotoxy(2, 13);
    cout << "   Y:::::Y Y:::::Y   O:::::O     O:::::O U:::::D     D:::::U             L:::::L               O:::::O     O:::::OS:::::S              E:::::E             \n";
    gotoxy(2, 14);
    cout << "    Y:::::Y:::::Y    O:::::O     O:::::O U:::::D     D:::::U             L:::::L               O:::::O     O:::::O S::::SSSS           E::::::EEEEEEEEEE   \n";
    gotoxy(2, 15);
    cout << "     Y:::::::::Y     O:::::O     O:::::O U:::::D     D:::::U             L:::::L               O:::::O     O:::::O  SS::::::SSSSS      E:::::::::::::::E   \n";
    gotoxy(2, 16);
    cout << "      Y:::::::Y      O:::::O     O:::::O U:::::D     D:::::U             L:::::L               O:::::O     O:::::O    SSS::::::::SS    E:::::::::::::::E   \n";
    gotoxy(2, 17);
    cout << "       Y:::::Y       O:::::O     O:::::O U:::::D     D:::::U             L:::::L               O:::::O     O:::::O       SSSSSS::::S   E::::::EEEEEEEEEE   \n";
    gotoxy(2, 18);
    cout << "       Y:::::Y       O:::::O     O:::::O U:::::D     D:::::U             L:::::L               O:::::O     O:::::O            S:::::S  E:::::E             \n";
    gotoxy(2, 19);
    cout << "       Y:::::Y       O::::::O   O::::::O U::::::U   U::::::U             L:::::L         LLLLLLO::::::O   O::::::O            S:::::S  E:::::E       EEEEEE\n";
    gotoxy(2, 20);
    cout << "       Y:::::Y       O:::::::OOO:::::::O U:::::::UUU:::::::U           LL:::::::LLLLLLLLL:::::LO:::::::OOO:::::::OSSSSSSS     S:::::SEE::::::EEEEEEEE:::::E\n";
    gotoxy(2, 21);
    cout << "    YYYY:::::YYYY     OO:::::::::::::OO   UU:::::::::::::UU            L::::::::::::::::::::::L OO:::::::::::::OO S::::::SSSSSS:::::SE::::::::::::::::::::E\n";
    gotoxy(2, 22);
    cout << "    Y:::::::::::Y       OO:::::::::OO       UU:::::::::UU              L::::::::::::::::::::::L   OO:::::::::OO   S:::::::::::::::SS E::::::::::::::::::::E\n";
    gotoxy(2, 23);
    cout << "    YYYYYYYYYYYYY         OOOOOOOOO           UUUUUUUUU                LLLLLLLLLLLLLLLLLLLLLLLL     OOOOOOOOO      SSSSSSSSSSSSSSS   EEEEEEEEEEEEEEEEEEEEEE\n\033[0m";
}

void instructionsHeader(int x, int y) {
    gotoxy(x + 25, y + 5);
    cout << "\033[33m$$$$$$\\ $$\\   $$\\  $$$$$$\\ $$$$$$$$\\ $$$$$$$\\  $$\\   $$\\  $$$$$$\\ $$$$$$$$\\ $$$$$$\\  $$$$$$\\  $$\\   $$\\  $$$$$$\\  " << endl;
    gotoxy(x + 25, y + 6);
    cout << "\\_$$  _|$$$\\  $$ |$$  __$$\\\\__$$  __|$$  __$$\\ $$ |  $$ |$$  __$$\\\\__$$  __|\\_$$  _|$$  __$$\\ $$$\\  $$ |$$  __$$\\ " << endl;
    gotoxy(x + 25, y + 7);
    cout << "  $$ |  $$$$\\ $$ |$$ /  \\__|  $$ |   $$ |  $$ |$$ |  $$ |$$ /  \\__|  $$ |     $$ |  $$ /  $$ |$$$$\\ $$ |$$ /  \\__|" << endl;
    gotoxy(x + 25, y + 8);
    cout << "  $$ |  $$ $$\\$$ |\\$$$$$$\\    $$ |   $$$$$$$  |$$ |  $$ |$$ |        $$ |     $$ |  $$ |  $$ |$$ $$\\$$ |\\$$$$$$\\  " << endl;
    gotoxy(x + 25, y + 9);
    cout << "  $$ |  $$ \\$$$$ | \\____$$\\   $$ |   $$  __$$< $$ |  $$ |$$ |        $$ |     $$ |  $$ |  $$ |$$ \\$$$$ | \\____$$\\ " << endl;
    gotoxy(x + 25, y + 10);
    cout << "  $$ |  $$ |\\$$$ |$$\\   $$ |  $$ |   $$ |  $$ |$$ |  $$ |$$ |  $$\\   $$ |     $$ |  $$ |  $$ |$$ |\\$$$ |$$\\   $$ |" << endl;
    gotoxy(x + 25, y + 11);
    cout << "$$$$$$\\ $$ | \\$$ |\\$$$$$$  |  $$ |   $$ |  $$ |\\$$$$$$  |\\$$$$$$  |  $$ |   $$$$$$\\  $$$$$$  |$$ | \\$$ |\\$$$$$$  |" << endl;
    gotoxy(x + 25, y + 12);
    cout << "\\______|\\__|  \\__| \\______/   \\__|   \\__|  \\__| \\______/  \\______/   \\__|   \\______| \\______/ \\__|  \\__| \\______/ \033[0m" << endl;
}

void instructions(int x, int y) {
    gotoxy(x + 28, y + 15);
    cout << "\033[36m1. The objective of the game is to clear the grid without hitting a mine." << endl;
    gotoxy(x + 28, y + 16);
    cout << "2.  Open a tile to reveal what's underneath it." << endl;
    gotoxy(x + 28, y + 17);
    cout << "3.  if you suspect there's a mine then leave that  col & row." << endl;
    gotoxy(x + 28, y + 18);
    cout << "4. Numbers on revealed tiles indicate how many mines are adjacent to that tile." << endl;
    gotoxy(x + 28, y + 19);
    cout << "5. Use the numbers to figure out where the mines are hidden." << endl;
    gotoxy(x + 28, y + 20);
    cout << "6. If you open a tile with a mine, the game is over." << endl;
    gotoxy(x + 28, y + 21);
    cout << "7. To win, be careful to all mines and open all safe tiles.\033[0m" << endl;
}

int gameMenu(int x, int y) {
    int option;
    gotoxy(x + 27, y + 13);
    cout << "\033[32m1. Play new game." << endl;
    gotoxy(x + 27, y + 14);
    cout << "2. Instructions." << endl;
    gotoxy(x + 27, y + 15);
    cout << "3. Highest score." << endl;
    gotoxy(x + 27, y + 16);
    cout << "4. Hint.\033[0m" << endl;
    gotoxy(x + 27, y + 17);
    cout << "\033[31m5. Exit\033[0m" << endl << endl << endl << endl;
    gotoxy(x + 27, y + 18);
    cout << "\033[36mEnter your option.\033[0m";
    cin >> option;
    return option;
}

void hint(int x, int y) {
    gotoxy(x + 35, y + 16);
    cout << "\033[35m-> Use logic to deduce which tiles are safe to open." << endl;
    gotoxy(x + 35, y + 17);
    cout << "-> Avoid random clicks; analyze the clues carefully." << endl;
    gotoxy(x + 35, y + 18);
    cout << "Good Luck and Have Fun!" << endl;
    gotoxy(x + 35, y + 19);
    cout << "=============================\033[0m" << endl << endl;
}

void hintHeader(int x, int y) {
    gotoxy(x + 32, y + 5);
    cout << "\033[33m __    __  ______  __    __  ________ " << endl;
    gotoxy(x + 32, y + 6);
    cout << "|  \\  |  \\|      \\|  \\  |  \\|        \\" << endl;
    gotoxy(x + 32, y + 7);
    cout << "| $$  | $$ \\$$$$$$| $$\\ | $$ \\$$$$$$$$" << endl;
    gotoxy(x + 32, y + 8);
    cout << "| $$__| $$  | $$  | $$$\\| $$   | $$   " << endl;
    gotoxy(x + 32, y + 9);
    cout << "| $$    $$  | $$  | $$$$\\ $$   | $$   " << endl;
    gotoxy(x + 32, y + 10);
    cout << "| $$$$$$$$  | $$  | $$\\$$ $$   | $$   " << endl;
    gotoxy(x + 32, y + 11);
    cout << "| $$  | $$ _| $$_ | $$ \\$$$$   | $$   " << endl;
    gotoxy(x + 32, y + 12);
    cout << "| $$  | $$|   $$ \\| $$  \\$$$   | $$   " << endl;
    gotoxy(x + 32, y + 13);
    cout << " \\$$   \\$$ \\$$$$$$ \\$$   \\$$    \\$$   \033[0m" << endl << endl << endl;
}

void box() {
    gotoxy(100, 15);
    cout << "------------------------" << endl;
    gotoxy(100, 16);
    cout << "|                      |" << endl;
    gotoxy(100, 17);
    cout << "| minutes:             |" << endl;
    gotoxy(100, 18);
    cout << "|                      |" << endl;
    gotoxy(100, 19);
    cout << "| seconds:             |" << endl;
    gotoxy(100, 20);
    cout << "|                      |" << endl;
    gotoxy(100, 21);
    cout << "------------------------" << endl;
}

void totalTriesMoved(int moveCount) {
    system("cls");
    cout << "At the end of game, You did " << moveCount << " tries." << endl;
    pause();
}