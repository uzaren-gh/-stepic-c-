#include <iostream>
#include <cmath>
#include <vector>
#include <chrono>

using namespace std;
// working with matrices
void transposeMatrix(vector<vector<int>> &board);
void reflectPrimaryDiagonal(vector<vector<int>> &board);
void reflectSecondaryDiagonal(vector<vector<int>> &board);
void reflectBoardGorizontally(vector<vector<int>> &board);
void reflectBoardVertically(vector<vector<int>> &board);
void turnBoard(vector<vector<int>> &board, bool);
bool areMatricesEqual(vector<vector<int>> &first_board, vector<vector<int>> &second_board);
void printMatrix(vector<vector<int>> &board);

void removeRedundant(vector<vector<vector<int>>> &snapshots, vector<vector<int>> &board, int startIndex, int &cnt);

// solving Queens
int solveNQueens(int);
int solveRecursive(vector<vector<int>> &board, int);
bool isSafe(vector<vector<int>> &board, int row, int col);



vector<vector<vector<int>>> snapshots;

int main()
{

	// for (int n = 5; n < 15; n++)
	// {
	// 	using clock = chrono::high_resolution_clock;
	// 	auto t1 = clock::now();
	// 	int cntr = solveNQueens(n);
	// 	auto t2 = clock::now();
	// 	auto dur = chrono::duration_cast<chrono::milliseconds>(t2 - t1);
	// 	cout << "for " << n << ":  " << cntr << "  " << "Elapsed: " << dur.count() << " ms\n";
	// }

	int n;
	cin >> n;
	int cnt = solveNQueens(n);

	cout << "cnt = " << cnt << endl;

	int reduce_cnt = cnt;

	for (int i = 0; i < snapshots.size(); i++)
	{

		auto temp = snapshots[i];

		turnBoard(temp, true); // turn on 90
		removeRedundant(snapshots, temp, i + 1, reduce_cnt);

		turnBoard(temp, true); // turn on 180
		removeRedundant(snapshots, temp, i + 1, reduce_cnt);

		turnBoard(temp, true); // turn on 270
		removeRedundant(snapshots, temp, i + 1, reduce_cnt);

		temp = snapshots[i];
		reflectPrimaryDiagonal(temp);
		removeRedundant(snapshots, temp, i + 1, reduce_cnt);

		temp = snapshots[i];
		reflectSecondaryDiagonal(temp);
		removeRedundant(snapshots, temp, i + 1, reduce_cnt);

		temp = snapshots[i];
		reflectBoardGorizontally(temp); // gorizontally reflect
		removeRedundant(snapshots, temp, i + 1, reduce_cnt);

		temp = snapshots[i];
		reflectBoardVertically(temp); // vertically reflect
		removeRedundant(snapshots, temp, i + 1, reduce_cnt);
	}

	cout << endl;
	cout << "reduce_cnt = " << reduce_cnt;

	return 0;
}

int solveNQueens(int n)
{
	vector<vector<int>> board(n, vector<int>(n, 0));
	return solveRecursive(board, 0);
}

int solveRecursive(vector<vector<int>> &board, int col)
{
	int n = board.size();

	if (col >= n)
	{
		auto snapshot = board;
		snapshots.push_back(snapshot);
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

void reflectBoardGorizontally(vector<vector<int>> &board)
{
	int n = board.size();
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n / 2; j++)
		{
			swap(board[i][j], board[i][n - 1 - j]);
		}
	}
}

void reflectBoardVertically(vector<vector<int>> &board)
{
	int n = board.size();
	for (int j = 0; j < n; j++)
	{
		for (int i = 0; i < n / 2; i++)
		{
			swap(board[i][j], board[n - i - 1][j]);
		}
	}
}

void transposeMatrix(vector<vector<int>> &board)
{
	int n = board.size();
	for (int i = 0; i < n; i++)
	{
		for (int j = i + 1; j < n; j++)
		{
			std::swap(board[i][j], board[j][i]);
		}
	}
}

void reflectPrimaryDiagonal(vector<vector<int>> &board)
{
	transposeMatrix(board);
}

void reflectSecondaryDiagonal(vector<vector<int>> &board)
{
	int n = board.size();
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n - i; j++)
		{
			swap(board[i][j], board[n - 1 - j][n - 1 - i]);
		}
	}
}

void turnBoard(vector<vector<int>> &board, bool clockwise)
{
	transposeMatrix(board);
	clockwise ? reflectBoardGorizontally(board) : reflectBoardVertically(board);
}

bool areMatricesEqual(vector<vector<int>> &first_board, vector<vector<int>> &second_board)
{
	int n = first_board.size();
	int m = second_board.size();

	if (n != m)
		return false;

	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			if (first_board[i][j] != second_board[i][j])
			{
				return false;
			}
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
	cout << "---------------------" << endl;
}

void removeRedundant(vector<vector<vector<int>>> &snapshots, vector<vector<int>> &board, int startIndex, int &cnt)
{
	for (int k = startIndex; k < snapshots.size(); k++)
	{
		if (areMatricesEqual(board, snapshots[k]))
		{
			snapshots.erase(snapshots.begin() + k);
			cnt--;
		}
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