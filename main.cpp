#include <iostream>
#include <cmath>
#include <vector>
#include <chrono>

using namespace std;

int solveNQueens(int);
int solveRecursive(vector<vector<int>> &board, int);
bool isSafe(vector<vector<int>> &board, int row, int col);

void printMatrix(vector<vector<int>> &board);

int main()
{

	for (int n = 5; n < 15; n++)
	{
		using clock = chrono::high_resolution_clock;
		auto t1 = clock::now();
		int cntr = solveNQueens(n);
		auto t2 = clock::now();
		auto dur = chrono::duration_cast<chrono::milliseconds>(t2 - t1);
		cout << "for " << n << ":  " << cntr << "  " << "Elapsed: " << dur.count() << " ms\n";
	}

	// int n;
	// cin >> n;
	// solveNQueens(n);
	// cout << "cntr = " << cntr << endl;

	return 0;
}

int solveNQueens(int n)
{

	vector<vector<int>> board(n, vector<int>(n, 0));
	return solveRecursive(board, 0);
	// cout << "cntr = " << cntr << endl;
}

int solveRecursive(vector<vector<int>> &board, int col)
{
	int n = board.size();

	if (col >= n)
	{
		// auto snapshot = board;
		// printMatrix(snapshot);
		// cout << "----------------------\n";
		return 1;
	}

	int total = 0;
	for (int row = 0; row < n; row++)
	{
		if (isSafe(board, row, col))
		{
			board[row][col] = 1;
			total += solveRecursive(board, col + 1);
			board[row][col] = 0;
		}
	}

	return total;
}

bool isSafe(vector<vector<int>> &board, int row, int col)
{
	for (int i = 0; i < col; i++)
	{
		if (board[row][i] == 1)
		{
			return false;
		}

		if (row - i - 1 >= 0 && col - i - 1 >= 0 &&
			board[row - i - 1][col - i - 1] == 1)
		{
			return false;
		}

		if (row + i + 1 < (int)board.size() && col - i - 1 >= 0 &&
			board[row + i + 1][col - i - 1] == 1)
		{
			return false;
		}
	}

	return true;
}

void printMatrix(vector<vector<int>> &board)
{
	int n = board.size();
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			cout << board[i][j] << " ";
		}
		cout << endl;
	}
}

// 1 0 0 0 0 0 0 0
// 0 0 0 0 0 0 0 0
// 0 1 0 0 0 0 0 0
// 0 0 0 0 0 0 0 0
// 0 0 1 0 0 0 0 0
// 0 0 0 0 0 0 0 0
// 0 0 0 0 0 0 0 0
// 0 0 0 0 0 0 0 0

//   vector<vector<int>> board1 = {
//  {1, 0, 0, 0, 0, 0, 0, 0},
//  {0, 0, 0, 0, 0, 0, 0, 0},
//  {0, 1, 0, 0, 0, 0, 0, 0},
//  {0, 0, 0, 0, 0, 0, 0, 0},
//  {0, 0, 1, 0, 0, 0, 0, 0},
//  {0, 0, 0, 0, 0, 0, 0, 0},
//  {0, 0, 0, 0, 0, 0, 0, 0},
//  {0, 0, 0, 0, 0, 0, 0, 0},
// };

// vector<vector<int>> board2 = {
//  {1, 0, 0, 0, 0, 0, 0},
//  {0, 0, 0, 0, 0, 0, 0},
//  {0, 1, 0, 0, 0, 0, 0},
//  {0, 0, 0, 0, 0, 0, 0},
//  {0, 0, 1, 0, 0, 0, 0},
//  {0, 0, 0, 0, 0, 0, 0},
//  {0, 0, 0, 0, 0, 0, 0},
// };

// cout << boolalpha << isSafeAdd(board1, 3, 4) << endl;

// cout << boolalpha << isSafeAdd(board2, 3, 4);