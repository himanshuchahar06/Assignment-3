#include <stdio.h>

char board[3][3];   // 3x3 board

void initBoard(){
    for(int i=0;i<3;i++) {
        for(int j=0;j<3;j++)
            board[i][j] = ' ';
    }
}

void printBoard(){
    printf("\n");
    printf(" %c | %c | %c \n",board[0][0],board[0][1],board[0][2]);
    printf("---+---+---\n");
    printf(" %c | %c | %c \n",board[1][0],board[1][1],board[1][2]);
    printf("---+---+---\n");
    printf(" %c | %c | %c \n\n",board[2][0],board[2][1],board[2][2]);
}

int Winner() {
    // rows
    for(int i=0;i<3;i++){
        if(board[i][0] == board[i][1] &&
           board[i][1] == board[i][2] &&
           board[i][0] != ' ')
            return 1;
    }
    // columns
    for(int i=0;i<3;i++){
        if(board[0][i] == board[1][i] &&
           board[1][i] == board[2][i] &&
           board[0][i] != ' ')
            return 1;
    }
    // diagonals
    if(board[0][0] == board[1][1] &&
       board[1][1] == board[2][2] &&
       board[0][0] != ' ')
        return 1;

    if(board[0][2] == board[1][1] &&
       board[1][1] == board[2][0] &&
       board[0][2] != ' ')
        return 1;

    return 0;
}

int boardFull() {
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            if(board[i][j] == ' ')
                return 0;
    return 1;
}

int main() {
    int row, col;
    char player = 'X';

    initBoard();

    while(1) {
        printBoard();
        printf("Player %c, enter row (1-3) and column (1-3): ", player);
        scanf("%d %d", &row, &col);

        row--; col--;   // convert to 0 index

        if(row<0 || row>2 || col<0 || col>2) {
            printf("Invalid position! Try again.\n");
            continue;
        }

        if(board[row][col] != ' ') {
            printf("Cell already taken! Try again.\n");
            continue;
        }

        board[row][col] = player;

        if(Winner()) {
            printBoard();
            printf("Player %c wins! ??\n", player);
            break;
        }

        if(boardFull()) {
            printBoard();
            printf("It's a draw!\n");
            break;
        }

        // Switch player
        player = (player == 'X') ? 'O' : 'X';
    }

    return 0;
}