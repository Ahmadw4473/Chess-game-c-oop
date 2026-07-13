#include<iostream>
#include<iomanip>
#include<string>
#include <cstdlib>

#define YELLOW "\033[33m"
#define RED "\033[31m"
#define RESET "\033[0m"

using namespace std;
enum pieceType { p, r, n, k, q, b };
class Piece {
protected:
	char symbol;
	char color;
	int i;
	int	j;
	pieceType pt;

public:
	void seti(int x) {
		i = x;
	}
	void setj(int x) {
		j = x;
	}
	Piece() {
		symbol = '.';
	}
	Piece(int pi, int pj, char c) {
		i = pi;
		j = pj;
		color = c;
	}
	char getSymbol() {
		return symbol;
	}
	char getcolor() {
		return color;
	}
	int geti() {
		return i;
	}
	int getj() {
		return j;
	}
	pieceType getPieceType() const {
		return pt;
	}
	virtual bool validate(int cx, int cy, int mx, int my, Piece* arr[8][8]) { return true; }
};
bool bishopLogic(int cx, int cy, int mx, int my, Piece* arr[8][8]);
bool rookLogic(int cx, int cy, int mx, int my, Piece* arr[8][8]);
bool pathCheck(int cx, int cy, int mx, int my, Piece* arr[8][8]);
bool kingCheck(Piece* arr[8][8], char t);
bool hasValidMoves(Piece* arr[8][8], char t);


class Pawn :public Piece {
	int init_i, init_j;

public:
	Pawn() {}
	Pawn(int pi, int pj, char c) :Piece(pi, pj, c) {

		symbol = 'P';
		pt = p;
		init_i = i;
		init_j = j;

	}
	bool validate(int cx, int cy, int mx, int my, Piece* arr[8][8]) {
		if (arr[cx][cy]->getcolor() == 'w')
		{
			if (cx == init_i && cy == init_j)
			{
				if (mx == cx - 2 && arr[cx - 1][cy] == nullptr) {
					if (my == cy && arr[mx][my] == nullptr)
					{
						return true;
					}
				}
				else if (mx == cx - 1)
				{
					if (my == cy && arr[mx][my] == nullptr)
					{
						return true;
					}
					else if ((my == cy + 1) && (arr[mx][my] != nullptr) && arr[mx][my]->getcolor() != arr[cx][cy]->getcolor())
					{
						return true;
					}
					else if ((my == cy - 1) && (arr[mx][my] != nullptr) && arr[mx][my]->getcolor() != arr[cx][cy]->getcolor())
					{
						return true;
					}
				}

			}
			else {
				if (mx == cx - 1)
				{
					if (my == cy && arr[mx][my] == nullptr)
					{
						return true;
					}
					else if ((my == cy + 1) && (arr[mx][my] != nullptr) && arr[mx][my]->getcolor() != arr[cx][cy]->getcolor())
					{
						return true;
					}
					else if ((my == cy - 1) && (arr[mx][my] != nullptr) && arr[mx][my]->getcolor() != arr[cx][cy]->getcolor())
					{
						return true;
					}
				}
			}

		}
		else {
			if (cx == init_i && cy == init_j)
			{
				if (mx == cx + 2 && arr[cx + 1][cy] == nullptr) {
					if (my == cy && arr[mx][my] == nullptr)
					{
						return true;
					}
				}
				else if (mx == cx + 1)
				{
					if (my == cy && arr[mx][my] == nullptr)
					{
						return true;
					}
					else if ((my == cy + 1) && (arr[mx][my] != nullptr) && arr[mx][my]->getcolor() != arr[cx][cy]->getcolor())
					{
						return true;
					}
					else if ((my == cy - 1) && (arr[mx][my] != nullptr) && arr[mx][my]->getcolor() != arr[cx][cy]->getcolor())
					{
						return true;
					}
				}

			}
			else {
				if (mx == cx + 1)
				{
					if (my == cy && arr[mx][my] == nullptr)
					{
						return true;
					}
					else if ((my == cy + 1) && (arr[mx][my] != nullptr) && arr[mx][my]->getcolor() != arr[cx][cy]->getcolor())
					{
						return true;
					}
					else if ((my == cy - 1) && (arr[mx][my] != nullptr) && arr[mx][my]->getcolor() != arr[cx][cy]->getcolor())
					{
						return true;
					}
				}
			}

		}
		return false;
	}

};
class Rook :public Piece {

public:
	Rook() {
	}
	Rook(int pi, int pj, char c) :Piece(pi, pj, c) {

		symbol = 'R';
		pt = r;

	}
	bool validate(int cx, int cy, int mx, int my, Piece* arr[8][8]) {
		return rookLogic(cx, cy, mx, my, arr);
	}
};
class Knight :public Piece {

public:
	Knight() {
	}
	Knight(int pi, int pj, char c) :Piece(pi, pj, c) {
		symbol = 'N';
		pt = n;


	}
	bool validate(int cx, int cy, int mx, int my, Piece* arr[8][8]) {
		if (mx == cx - 1 || mx == cx + 1)
		{
			if (my == cy - 2 || my == cy + 2)
			{
				return true;
			}
		}
		else if (my == cy + 1 || my == cy - 1)
		{
			if (mx == cx + 2 || mx == cx - 2)
			{
				return true;
			}
		}
		return false;

	}

};

class Bishop :public Piece {

public:
	Bishop() {
	}
	Bishop(int pi, int pj, char c) :Piece(pi, pj, c) {

		pt = b;
		symbol = 'B';

	}
	bool validate(int cx, int cy, int mx, int my, Piece* arr[8][8]) {

		return bishopLogic(cx, cy, mx, my, arr);

	}
};
class Queen :public Piece {

public:
	Queen() {
	}
	Queen(int pi, int pj, char c) :Piece(pi, pj, c) {

		symbol = 'Q';
		pt = q;

	}

	bool validate(int cx, int cy, int mx, int my, Piece* arr[8][8]) {
		if (bishopLogic(cx, cy, mx, my, arr) || rookLogic(cx, cy, mx, my, arr))
		{
			return true;
		}
		return false;
	}

};
class King :public Piece {
	bool check;

public:
	King() {
	}
	King(int pi, int pj, char c) :Piece(pi, pj, c) {
		pt = k;
		symbol = 'K';
		check = false;

	}
	bool validate(int cx, int cy, int mx, int my, Piece* arr[8][8]) {

		if (my == cy)
		{
			if (mx == cx + 1 || mx == cx - 1)
			{
				return true;
			}
		}
		else if (mx == cx)
		{
			if (my == cy + 1 || my == cy - 1)
			{
				return true;
			}
		}
		else if ((mx == (cx - 1)) && (my == (cy - 1)))
		{
			return true;
		}
		else if ((mx == (cx + 1)) && (my == (cy + 1)))
		{
			return true;
		}
		else if ((mx == (cx + 1)) && (my == (cy - 1)))
		{
			return true;
		}
		else if ((mx == (cx - 1)) && (my == (cy + 1)))
		{
			return true;
		}
		return false;
	}

};

class Board {
	Piece* arr[8][8];
public:
	Board()
	{
		for (int i = 0; i < 8; i++)
		{
			for (int j = 0;j < 8; j++) {
				arr[i][j] = nullptr;
			}
		}

		for (int i = 0; i < 8; i++)
		{


			for (int j = 0; j < 8;j++) {


				if (i == 0)
				{
					if (j == 0)
					{
						arr[i][j] = new Rook(i, j, 'b');
					}
					else if (j == 1)
					{
						arr[i][j] = new Knight(i, j, 'b');
					}
					else if (j == 2)
					{
						arr[i][j] = new Bishop(i, j, 'b');
					}
					else if (j == 3)
					{
						arr[i][j] = new Queen(i, j, 'b');
					}
					else if (j == 4)
					{
						arr[i][j] = new King(i, j, 'b');
					}
					else if (j == 5)
					{
						arr[i][j] = new Bishop(i, j, 'b');
					}
					else if (j == 6)
					{
						arr[i][j] = new Knight(i, j, 'b');
					}
					else if (j == 7)
					{
						arr[i][j] = new Rook(i, j, 'b');
					}

				}
				else if (i == 1)
				{
					for (int j = 0;j < 8;j++) {
						arr[i][j] = new Pawn(i, j, 'b');
					}
				}
				else if (i == 6)
				{
					for (int j = 0;j < 8;j++) {
						arr[i][j] = new Pawn(i, j, 'w');
					}
				}
				else if (i == 7)
				{
					if (j == 0)
					{
						arr[i][j] = new Rook(i, j, 'w');
					}
					else if (j == 1)
					{
						arr[i][j] = new Knight(i, j, 'w');
					}
					else if (j == 2)
					{
						arr[i][j] = new Bishop(i, j, 'w');
					}
					else if (j == 3)
					{
						arr[i][j] = new Queen(i, j, 'w');
					}
					else if (j == 4)
					{
						arr[i][j] = new King(i, j, 'w');
					}
					else if (j == 5)
					{
						arr[i][j] = new Bishop(i, j, 'w');
					}
					else if (j == 6)
					{
						arr[i][j] = new Knight(i, j, 'w');
					}
					else if (j == 7)
					{
						arr[i][j] = new Rook(i, j, 'w');
					}

				}


			}
		}


	}
	void displayBoard() {


		for (int i = 0; i < 8; i++)
		{
			cout << setw(2) << i + 1 << "   ";

			for (int j = 0; j < 8; j++)
			{
				if (arr[i][j] != nullptr)
				{
					if (arr[i][j]->getcolor() == 'w') {
						cout << YELLOW << arr[i][j]->getSymbol() << RESET << " ";
					}
					else {
						cout << RED << arr[i][j]->getSymbol() << RESET << " ";
					}
				}
				else {
					cout << '.' << " ";
				}
			}

			cout << endl;

		}
		cout << endl;
		cout << "     a b c d e f g h" << endl;
	}
	void move(int cx, int cy, int mx, int my, char& t) {
		bool valid = false;

		if (cx < 0 || cx >= 8 || cy < 0 || cy >= 8 || mx < 0 || mx >= 8 || my < 0 || my >= 8) {
			cout << "Out of bounds" << endl;
			return;
		}
		if (arr[cx][cy] == nullptr || arr[cx][cy]->getcolor() != t) {
			cout << "Wrong turn. enter position again" << endl;
			return;
		}
		if (arr[mx][my] != nullptr && arr[mx][my]->getPieceType() == k) {
			cout << "Cannot capture the king!" << endl;
			return;
		}


		if (arr[cx][cy]->validate(cx, cy, mx, my, arr))
		{
			if (arr[mx][my] != nullptr && arr[mx][my]->getcolor() == arr[cx][cy]->getcolor())
			{
				cout << "Invalid move" << endl;
				return;
			}

			Piece* temp = arr[mx][my];
			arr[mx][my] = arr[cx][cy];
			arr[cx][cy] = nullptr;

			arr[mx][my]->seti(mx);
			arr[mx][my]->setj(my);

			bool check = kingCheck(arr, t);

			if (check) {
				arr[cx][cy] = arr[mx][my];
				arr[mx][my] = temp;

				arr[cx][cy]->seti(cx);
				arr[cx][cy]->setj(cy);

				if (temp != nullptr) {
					temp->seti(mx);
					temp->setj(my);
				}
				cout << "Move leaves king in check" << endl;
				return;
			}

			valid = true;

		}
		else {
			cout << "Invalid move" << endl;
		}

		if (valid)
		{
			char opponent = (t == 'w') ? 'b' : 'w';

			if (kingCheck(arr, opponent)) {
				cout << "check" << endl;
				

				if (!hasValidMoves(arr, opponent)) {
					cout << "checkmate " << (t == 'w' ? "White" : "Black") << " wins!" << endl;
					exit(0);
				}
			}
			if (t == 'w')
			{
				t = 'b';
			}
			else {
				t = 'w';
			}
		}
	}
	~Board() {
		for (int i = 0; i < 8; i++) {
			for (int j = 0; j < 8; j++) {
				if (arr[i][j] != nullptr) {
					delete arr[i][j];
					arr[i][j] = nullptr;
				}
			}
		}
	}
};
class Game {
	Board b;
	string cPos, mPos;
	char t;

public:
	void start() {
		t = 'w';
		while (true) {

			b.displayBoard();
			cout << "Enter the piece position(eg..b3): ";
			cin >> cPos;
			cout << "Enter the move position: ";
			cin >> mPos;
			while (cPos == mPos) {
				cout << "Enter valid input: " << endl;
				cout << "Enter the piece position(eg..b3): ";
				cin >> cPos;
				cout << "Enter the move position: ";
				cin >> mPos;
			}
			b.move(cPos[1] - '1', cPos[0] - 'a', mPos[1] - '1', mPos[0] - 'a', t);
			system("cls");

		}
	}
};
int main() {

	Game game;
	game.start();

	return 0;
}
bool pathCheck(int cx, int cy, int mx, int my, Piece* arr[8][8]) {
	int rStep;
	int cStep;

	if (mx > cx)
	{
		rStep = 1;
	}
	else if (mx < cx)
	{
		rStep = -1;
	}
	else {
		rStep = 0;
	}

	if (my > cy)
	{
		cStep = 1;
	}
	else if (my < cy)
	{
		cStep = -1;
	}
	else {
		cStep = 0;
	}

	int currRow = cx + rStep;
	int currCol = cy + cStep;

	while (currRow != mx || currCol != my) {
		if (arr[currRow][currCol] != nullptr) {
			return false;
		}
		currRow += rStep;
		currCol += cStep;
	}
	return true;
}
bool bishopLogic(int cx, int cy, int mx, int my, Piece* arr[8][8]) {
	if (abs(cx - mx) != abs(cy - my))
	{
		return false;
	}

	if (cx == mx && cy == my) {
		return false;
	}

	return pathCheck(cx, cy, mx, my, arr);
}
bool rookLogic(int cx, int cy, int mx, int my, Piece* arr[8][8]) {
	if (cx != mx && cy != my) {
		return false;
	}

	return pathCheck(cx, cy, mx, my, arr);
}
bool kingCheck(Piece* arr[8][8], char t) {
	int kx = -1, ky = -1;
	for (int i = 0; i < 8; i++)
	{
		for (int j = 0;j < 8;j++) {
			if (arr[i][j] != nullptr && arr[i][j]->getcolor() == t)
			{
				if (arr[i][j]->getPieceType() == k)
				{
					kx = i;
					ky = j;
				}
			}
		}
	}
	for (int i = 0; i < 8; i++)
	{
		for (int j = 0;j < 8;j++) {

			if (arr[i][j] != nullptr && arr[i][j]->getcolor() != t)
			{
				if (arr[i][j]->validate(i, j, kx, ky, arr))
				{
					return true;
				}
			}

		}
	}
	return false;
}

bool hasValidMoves(Piece* arr[8][8], char t) {
	for (int i = 0; i < 8; i++)
	{
		for (int j = 0; j < 8; j++)
		{
			if (arr[i][j] != nullptr && arr[i][j]->getcolor() == t)
			{
				for (int mi = 0; mi < 8; mi++)
				{
					for (int mj = 0; mj < 8; mj++)
					{
						if (arr[i][j]->validate(i, j, mi, mj, arr))
						{
							if (arr[mi][mj] != nullptr && arr[mi][mj]->getcolor() == t)
							{
								continue;
							}

							Piece* temp = arr[mi][mj];
							arr[mi][mj] = arr[i][j];
							arr[i][j] = nullptr;

							int oldi = arr[mi][mj]->geti();
							int oldj = arr[mi][mj]->getj();
							arr[mi][mj]->seti(mi);
							arr[mi][mj]->setj(mj);

							bool stillCheck = kingCheck(arr, t);

							arr[i][j] = arr[mi][mj];
							arr[mi][mj] = temp;
							arr[i][j]->seti(oldi);
							arr[i][j]->setj(oldj);

							if (!stillCheck)
							{
								return true;
							}
						}
					}
				}
			}
		}
	}
	return false;
}