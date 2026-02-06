//HEX

#include <iostream>
#include <stdio.h>
#include <stdlib.h>

using namespace std;

struct Node {
	int x;
	int y;
	Node* next;
	Node(int x, int y) :x(x), y(y), next(nullptr){}
};

struct List {
	Node* head;

	List(): head(nullptr){}

	bool isEmpty() const {
		return head == nullptr;
	}

	Node* front() {
		return head;
	}

	void addFront(int x, int y) {
		Node* newNode = new Node(x, y);
		newNode->next = head;
		head = newNode;
	}

	void removeFront() {
		if (!isEmpty()) {
			Node* tmp = head;
			head = head->next;
			delete tmp;
		}
	}

	~List() {
		while (!isEmpty())
			removeFront();
	}
};

struct Board {
	char** boardData;
	int boardSize;

	//constructor
	explicit Board(int size) : boardSize(size) {
		boardData = new char* [boardSize];
		for (int i = 0; i < boardSize; i++) {
			boardData[i] = new char[boardSize];
		}
	}

	//copy constructor
	Board(const Board& other) : boardSize(other.boardSize) {
		boardData = new char* [boardSize];
		for (int i = 0; i < boardSize; i++) {
			boardData[i] = new char[boardSize];
			for (int j = 0; j < boardSize; j++)
				boardData[j][i] = other.boardData[j][i];
		}
	}

	Board& operator=(const Board& other) {
		if (this != &other) {
			for (int i = 0; i < boardSize; i++)
				delete[] boardData[i];

			delete[] boardData;

			boardSize = other.boardSize;
			boardData = new char* [boardSize];
			for (int i = 0; i < boardSize; i++) {
				boardData[i] = new char[boardSize];
				for (int j = 0; j < boardSize; j++)
					boardData[i][j] = other.boardData[i][j];
			}
		}
		return *this;
	}

	~Board() {
		for (int i = 0; i < boardSize; i++) {
			delete[] boardData[i];
		}
		delete[] boardData;
	}
};

void pawns_number(Board* board) {	//info about quantity of all pawns in board [0;121]
	int sum = 0;
	//go throught all fields and increment 'sum' when I find char 'r' or 'b'
	for (int i = 0; i < board->boardSize; i++) {
		for (int ii = 0; ii < board->boardSize; ii++) {
			if (board->boardData[ii][i] == 'r' || board->boardData[ii][i] == 'b')
				sum++;
		}
	}
	if(sum>=0 && sum<=121)
		cout << sum;
}

//whether the number of red pawns is appropriate in relation to the number of blue pawns
bool is_board_correct(Board* board) {	
	int red = 0;
	int blue = 0;
	//count red and blue pawns by going throught all fields, and then check the condition
	for (int i = 0; i < board->boardSize; i++) {
		for (int ii = 0; ii < board->boardSize; ii++) {
			if (board->boardData[ii][i] == 'r')
				red++;
			else if (board->boardData[ii][i] == 'b')
				blue++;
		}
	}
	//the condition
	if (red == blue || (red - 1) == blue) return true;
	else return false;
}

bool traverse_the_board(Board* board, char gracz) {
	
	List toVisit;

	bool** visited = new bool* [board->boardSize];
	for (int i = 0; i < board->boardSize; i++) {
		visited[i] = new bool[board->boardSize];
		for (int j = 0; j < board->boardSize; j++) {
			visited[i][j] = false;
		}
	}

	if (gracz == 'r') {
		for (int i = 0; i < board->boardSize; i++) {
			if (board->boardData[0][i] == 'r') {
				toVisit.addFront(0, i);
				visited[0][i] = true;
			}
		}
	}

	if (gracz == 'b') {
		for (int i = 0; i < board->boardSize; i++) {
			if (board->boardData[i][0] == 'b') {
				toVisit.addFront(i, 0);
				visited[i][0] = true;
			}
		}
	}

	while (!toVisit.isEmpty()) {		//searching
		int x = toVisit.front()->x;
		int y = toVisit.front()->y;

		if (gracz == 'r' && x == board->boardSize - 1) {
			for (int i = 0; i < board->boardSize; i++) {
				delete[] visited[i];
			}
			delete[] visited;
			return true;
		}
		if (gracz == 'b' && y == board->boardSize - 1) {
			for (int i = 0; i < board->boardSize; i++) {
				delete[] visited[i];
			}
			delete[] visited;
			return true;
		}

		toVisit.removeFront();

		for (int i = -1; i <= 1; i++) {
			for (int j = -1; j <= 1; j++) {

				if (!(i + j == 0) && x+i<board->boardSize && x+i>=0 && y + j < board->boardSize && y + j >= 0 && board->boardData[x+i][y+j]==gracz && !visited[x+i][y+j]) {
					toVisit.addFront(x + i, y + j);
					visited[x + i][y + j] = true;
				}
			}
		}
	}

	for (int i = 0; i < board->boardSize; i++) {
			delete[] visited[i];
	}
	delete[] visited;

	return false;
}

void is_game_over(Board* board) {
	if (is_board_correct(board)) {
		if (traverse_the_board(board, 'r')) cout << "YES RED" << endl;
		else if (traverse_the_board(board, 'b')) cout << "YES BLUE" << endl;
		else cout << "NO" << endl;
	}
	else
		cout << "NO" << endl;
}

int read_size(char* buffer) {
	int i = 0;
	while (buffer[i] == ' ') {
		i++;
	}
	return ((i-1)/3)+1;
}

const int sizeOfLine = 75;

char** read_board(int size) {
	char buffer[sizeOfLine];
	char** board = new char*[size];	//indicators array

	for (int i = 0; i < size; i++) {
		board[i] = new char[size];	//for each pointer we create an array of elements (chars) | each array of pointers has a column of elements (chars) 
	}

	for (int line = 1; line < size * 2; line++) {
		fgets(buffer, sizeOfLine, stdin);

		int position = 0;
		while (buffer[position] == ' ')
			position++;
		if (line == size) position = 2;
		else {
			position += 4;	//we want to be on the first element
		}
		int iloscPol = 0;
		if (line <= size) iloscPol = line;
		else iloscPol = 2*size-line;

		//starting place for writing into the board
		int x = 0;
		int y = 0;
		if (line <= size) {
			y = line -1;
		}
		else {
			y = size-1;
			x = line - size;
		}

		for (int tile = 0; tile < iloscPol; tile++) {	//we go through all of tail in the board
			char who = buffer[position];

			board[x][y] = who;	//entering someone in the field
			x++;			//changing coordinates
			y--;
			position += 6;
		}
	}
	return board;
}

//=================================MAIN=========================================
int main() {
	char buffer[sizeOfLine];
	Board board(0);

	while(fgets(buffer, sizeOfLine, stdin)){	//we check whether the line is nullptr and enter the value into the buffer
		if (buffer[0] == ' ') {
			int size = read_size(buffer);		//size
			board = Board(size);				//board constructor
			board.boardData = read_board(size);	//date
			fgets(buffer, sizeOfLine, stdin);	//discard '---' at the end of the input
		}
		else {				
			if (strcmp(buffer, "BOARD_SIZE\n") == 0) {
				cout << board.boardSize << endl;
			}
			else if (strcmp(buffer, "PAWNS_NUMBER\n") == 0) {
				pawns_number(&board);
			}
			else if (strcmp(buffer, "IS_BOARD_CORRECT\n") == 0) {
				if (is_board_correct(&board))
					cout << "YES" << endl;
				else
					cout << "NO" << endl;
			}
			else if (strcmp(buffer, "IS_GAME_OVER\n") == 0) {
				is_game_over(&board);
			}
			cout << endl;
		}
	} 
		
	return 0;
}

