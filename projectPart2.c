/*Describe your approach:
1(a).I have used one for loop for each to check.For row,I have compared all the non empty numbers in target's row by looping a changing column in fixed row.
Once the program find identity(collision),it will output message and return 1 by setting the flag to 1.For column,it is similar just the changing one is row and fixed one is column.
1(b).For 3x3 subgrid,first I loop all the cell in the gameBoard,then,I filter the target subgrid by using integer division.Since the row and column is divided into subgrid by 3,
we can find that they will be same subgrid when they both get same result on integer dividing the row and the column by 3.Then,comparing non empty numbers in same subgrid and
the target number,we can find whether there is collision.

2(a).I save the puzzle into a txt file called "saveGame.txt" by file writing function in C.For the format,I followed the "puzzle.txt" one because it is simple to read and write the file and it is tidy.
2(b).I add the load option in the beginning of the program.When the program detected that the "saveGame.txt" is not empty(i.e. have save history),it will ask users whether load the save.
Otherwise, when the program find the the "saveGame.txt" is empty,it will straight start a new game without asking users.
2(c).It depends on the file name of the text files and the format of the text files.If the name of the text files is called "saveGame.txt",it can.For the format,if it is
only contains first 81 numbers for puzzle and next 81 numbers for solution(just like "puzzle.txt"),it can.If two conditions are met,loadPuzzle() will read the file and assign those numbers to myPuzzle[9][9] and mySolution[9][9].

3(a).I have made an integer array called "containnum[9]"to help for this.It is used to record whether a number is contained.containnum[n]==1 means it contains the number n+1 either in the target row or target column
or target subgrid.(i.e. containnum[0]==1 means it contains 1,containnum[1]==1 means it contains 2 and so on).At last a simple for loop for containnum is used to check
the possible numbers.Once it found there is a 0 in the array that means there is a number which is not contained in target row,column,subgrid,it will be one of the possible numbers in empty cell.
Therefore,at least one possible number can put so it will not be locked(i.e. fillable) so it return 1.
3(b).I use it for checking locked cell by inputting all the empty cells into the function.Once the program find that there is at least one empty cell is not fillable for all numbers,
that means locked cell exists,it will output locked cell message and losing message as the player is losed when locked cell exists.

*/


#include <stdio.h>
/* NO other header files are allowed */

/* NO global variables are allowed */


// Initialize the specified game board.
void initGameBoard(int gameBoard[][9], int puzzle[][9]) {
    int i,j;
    for (i=0;i<9;i++)
        for (j=0;j<9;j++)
            gameBoard[i][j]=puzzle[i][j];


}

/* Display the specified game board on the screen.
   You are required to exactly follow the output format stated in the project specification.
   IMPORTANT: Using other output format will result in mark deduction. */
void printGameBoard(int gameBoard[][9]) {
    int i,j;
    printf("  012 345 678\n");
    printf(" +---+---+---+\n");
    for (i=0;i<9;i++){
        printf("%d|",i);
        for (j=0;j<3;j++){
            if (gameBoard[i][j]==0)
                printf(" ");
                    else  if (gameBoard[i][j]==99)
                          printf("X");
                            else printf("%d",gameBoard[i][j]);
        }
        printf("|");
        for (j=3;j<6;j++){
            if (gameBoard[i][j]==0)
                printf(" ");
                    else  if (gameBoard[i][j]==99)
                          printf("X");
                            else printf("%d",gameBoard[i][j]);
        }
        printf("|");
        for (j=6;j<9;j++){
            if (gameBoard[i][j]==0)
                printf(" ");
                    else  if (gameBoard[i][j]==99)
                          printf("X");
                            else printf("%d",gameBoard[i][j]);
        }
        printf("|\n");
    if ((i==2) || (i==5) || (i==8)){
        printf(" +---+---+---+\n");
    }
}
}

/* inputBoard() reads a char '1' to '9', or 'H' from the player.
    You need to apply input validation, output error message, and ask the player to retry if its input is invalid.
    gameMode indicates if the game is run in Easy (0) or Hard (1) mode, so that you can determine if hint is allowed.
    * The function returns 1 if 'H' is inputted (i.e., the player uses a hint), returns -1 if an invalid input is read, and 0 otherwise (valid input). *
    IMPORTANT: Using other output format will result in mark deduction. */
int inputBoard(int gameBoard[][9], int x, int y, int sol[][9], int gameMode){
        char input;
         printf("Input a number [or H: hint]: ");
         scanf(" %c",&input);
         if (input>=49 && input<=57){
            gameBoard[x][y]=input-48;
            return 0;
         }      else if (input=='H'){
                    return 1;
                }     else if (input=='S'){
                    return 2;
                } else  {
                                    printf("Invalid Input.\n");
                                    return -1;
                                }

}



// This function outputs 1 if the gameBoard is finished (and identical to the solution), and 0 otherwise.
int checkFinish(int gameBoard[][9], int sol[][9]){
    int i,j,flag=1;
    for (i=0;i<9;i++)
        for (j=0;j<9;j++)
            if (gameBoard[i][j]!=sol[i][j]){
                flag=0;
            }
       return flag;
}


/* * Hard Mode *
    Check the (x, y) cell in the game board to see if it conflicts with other numbers in the same row/column/subgrid.
    You need to output messages to indicate incorrect answer.
    if (x,y) cell causes conflict in 2 or more categories, all such messages will be printed.
    The function returns 1 if (x, y) causes conflicts, and 0 otherwise.
    Hint: The return value can be used to update chances in main.
    IMPORTANT: Using other output format will result in mark deduction. */

int checkSolutionDetail(int gameBoard[][9], int x, int y){
   int flag=0,i,j;
   for (j=0;j<9;j++)
        if (gameBoard[x][j]==gameBoard[x][y] && j!=y){
            printf("Check again the numbers in row %d.\n",x);
            flag=1;
        }
   for (i=0;i<9;i++)
        if (gameBoard[i][y]==gameBoard[x][y] && i!=x){
            printf("Check again the numbers in column %d.\n",y);
            flag=1;
        }
    for (i=0;i<9;i++)
        for (j=0;j<9;j++){
            if ((i/3==x/3) && (j/3==y/3) && (i!=x || j!=y))
                if (gameBoard[i][j]==gameBoard[x][y]){
                    printf("Check again the numbers in the subgrid where (%d, %d) is at.\n",x,y);
                    flag=1;
                }
        }
       return flag;
}

/* * Part 2 *
    checkFillable() checks the row/column/subgrid that the cell (x, y) resides at given the current gameBoard.
    It determines if all the numbers in the same row + column + subgrid contain all numbers 1 - 9, i.e., the cell (x, y) cannot be filled (or is locked).
    It returns 0 if cell (x, y) is locked; and returns 1 if the cell (x, y) can be filled */
int checkFillable(int gameBoard[][9], int x, int y){
   int containnum[9]={0},i,j;
   for (i=0;i<9;i++){
       if (gameBoard[x][i]!=0)
       containnum[gameBoard[x][i]-1]=1;
   }
    for (i=0;i<9;i++){
       if (gameBoard[i][y]!=0)
       containnum[gameBoard[i][y]-1]=1;
   }
    for (i=0;i<9;i++)
        for (j=0;j<9;j++){
            if ((i/3==x/3) && (j/3==y/3) && gameBoard[i][j]!=0)
                {
                 containnum[gameBoard[i][j]-1]=1 ;
                }
        }
     for (i=0;i<9;i++)
        if (containnum[i]==0)
            return 1;
    return 0;
}

/*
    isLockBoard() determines if the input gameBoard contains a locked cell.
    If there is a locked cell, it prints a locked cell and returns 1.
    It returns 0 if the game board is free of locked cell
    Hint: loop through all empty cell and use checkFillable to aid in checking the cell.
    */
int isLockBoard(int gameBoard[][9]){
    int i,j;
    for (i=0;i<9;i++)
        for (j=0;j<9;j++)
            if (gameBoard[i][j]==0){
               if (checkFillable(gameBoard,i,j)==0){
                   printGameBoard(gameBoard);
                   printf("Cell (%d, %d) is locked.\n",i,j);
                   return 1;
               }
            }
    return 0;
}


/* * Part 2: Save and Load* */
// the savePuzzle function saves the gameBoard and solution to the file "saveGame.txt"
// You may add parameter to this function, e.g, the file to save.
// The program returns 1 if it successfully saves the file, and 0 otherwise.
int savePuzzle(int gameBoard[][9], int sol[][9]){
    FILE *fout;
    int i;
    fout=fopen("saveGame.txt","w");
    if (fout == NULL) {
        printf("Cannot open output file!\n");
        return 0;
    }
    for (i=0;i<9;i++){
              fprintf(fout,"%d %d %d %d %d %d %d %d %d\n",gameBoard[i][0],gameBoard[i][1],gameBoard[i][2],gameBoard[i][3],gameBoard[i][4],gameBoard[i][5],gameBoard[i][6],gameBoard[i][7],gameBoard[i][8]);
          }
          fprintf(fout,"\n");
          for (i=0;i<9;i++){
              fprintf(fout,"%d %d %d %d %d %d %d %d %d\n",sol[i][0],sol[i][1],sol[i][2],sol[i][3],sol[i][4],sol[i][5],sol[i][6],sol[i][7],sol[i][8]);
      }
    printf("Game Saved.\n");
    fclose(fout);
    return 1;
}

// the loadPuzzle function load the gameBoard and solution from the file "saveGame.txt"
// You may add parameter to this function, e.g, the file to load.
// The program returns 1 if it successfully loads the file, and 0 otherwise.
int loadPuzzle(int gameBoard[][9], int sol[][9]){
    FILE *fin;
    int i,j;
    fin=fopen("saveGame.txt","r");
    if (fin == NULL) {
        printf("Cannot open file!\n");
        return 0;
    }
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            fscanf(fin, "%d", &gameBoard[i][j]);
        }
    }
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            fscanf(fin, "%d", &sol[i][j]);
        }
    }
    fclose(fin);
    return 1;
}

// A helper function to craft a text file containing the inputs to fill in the puzzle according to the solution.
// Execute it to generate a text file that prints the inputs leading to a finished puzzle
// To Debug:
//  In Powershell, run: Get-Content .\textInput.txt | & .\main.exe
//  or simply run the program, copy and paste contents of the text file to console.
// You may modify the function as you wish
void printSolution(int puzzle[][9],int solution[][9]){
    FILE *fp;
    fp = fopen("textInput.txt", "w");
    if (fp == NULL) {printf("Error in writing file."); return;}

    fprintf(fp,"0\n"); // Change to 1 if runns in Hard mode
    for(int i=0; i<9; i++)
    for (int j=0; j<9; j++){
        if (puzzle[i][j]==0){
            fprintf(fp, "%d %d\n", i, j);
            fprintf(fp, "%d\n", solution[i][j]); // You may print a character to test Hint/Save-load function.
        }
    }
    fclose(fp);
}

/* The main function */
int main()
{
    /* Local variables */

    // Assume both mode uses same set of puzzle
    // In Part 2, read the puzzle and solution from puzzle.txt
    // You may input your puzzle to debug, e.g., replace some entries of the solution by 0

    // Game Board
    int gameBoard[9][9];

    // gameMode: {0: Easy  1: Hard}
    // chances is the no. of chances in hard mode
    // hintCount stores the no. of hint used.
    int gameMode, chances = 3, hintCount = 0;

    // store x, y coordinate of a cell
    int x, y,i,j;
    char ans;
    // number will store the puzzle ID (player's puzzle selection)
    int number;

    // Create YOUR local variables
    /* Initialize the local variables */
    int win = 0, validIn = 0, inputValid = 0;
    int check = 0;
    int myPuzzle[9][9];
    int mySolution[9][9];
    FILE *fptr;
    fptr=fopen("saveGame.txt","r");
    if ( fgetc(fptr) != EOF ){
        while(1){
        printf("Load the saved game (y/n)?");
        scanf("%c",&ans);
        if (ans=='y'){
            loadPuzzle(myPuzzle,mySolution);
            break;
        }  else if (ans=='n'){
            fptr=fopen("puzzle.txt","r");
    if (fptr == NULL) {
        printf("Cannot open file!\n");
        exit(1);
    }
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            fscanf(fptr, "%d", &myPuzzle[i][j]);
        }
    }
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            fscanf(fptr, "%d", &mySolution[i][j]);
        }
    }   break;

        }
    }
    } else {
    fptr=fopen("puzzle.txt","r");
    if (fptr == NULL) {
        printf("Cannot open file!\n");
        exit(1);
    }
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            fscanf(fptr, "%d", &myPuzzle[i][j]);
        }
    }
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            fscanf(fptr, "%d", &mySolution[i][j]);
        }
    }
    }

    fclose(fptr);

    while (1){
        printf("Enter the game mode [0: Easy. 1: Hard]: ");
        scanf("%d",&gameMode);
        if (gameMode==0){
            printf("You have selected Easy mode.\n");
            break;
        } else if (gameMode==1){
            printf("You have selected Hard mode.\n");
            break;
        } else printf("Invalid Input.\n");
    }

     initGameBoard(gameBoard, myPuzzle);


     while (win==0){

         int validIn=0,k;
         printGameBoard(gameBoard);
         while (validIn==0){
         printf("Select a row and column: ");
         scanf("%d%d",&x,&y);
         while(getchar()!='\n');
         if (x >= 9 || x < 0 || y >= 9 || y < 0){
             printf("Out of bound. Input Again.\n");
         } else if (gameBoard[x][y]!=0){
             printf("Occupied.\n");
         } else validIn=1;
         }

         gameBoard[x][y]=99;
         printGameBoard(gameBoard);

        k=inputBoard(gameBoard, x, y, mySolution, gameMode);
       if (k==2){
           gameBoard[x][y]=0;
          if (savePuzzle(gameBoard,mySolution)==1){
          exit(1);
          }
       }
       if (k==1 && gameMode==0){
            hintCount++;
            gameBoard[x][y]=mySolution[x][y];
       }
       if (k==1 && gameMode==1){
            printf("No hint in Hard mode.\n");
            gameBoard[x][y]=0;
       }
        if (k==0)   {

                        if (gameMode==0){
                            if (gameBoard[x][y]!=mySolution[x][y]){
                            printf("Sorry, %d should not be placed at (%d, %d).\n",gameBoard[x][y],x,y);
                            gameBoard[x][y]=0;
                            }
                        } else if (gameMode==1){
                            if (checkSolutionDetail(gameBoard,x,y)==1){
                             gameBoard[x][y]=0;
                            chances--;
                            if (chances>0)
                                printf("You have %d chances left.\n",chances);
                            }
            }
        }
        if (k==-1)
            gameBoard[x][y]=0;
        if (chances==0)
            break;
        if (gameMode==1)
            if (isLockBoard(gameBoard)==1){
            printf("Board is locked.\n");
            break;
        }
        if (checkFinish(gameBoard, mySolution)==1)
            win=1;

    }


     if (win==1 && gameMode==0){
     printGameBoard(gameBoard);
     printf("Congratulations! You have finished a puzzle in easy mode and used %d hints.",hintCount);
     } else if (win==1 && gameMode==1){
          printGameBoard(gameBoard);
     printf("Congratulations! You have finished a puzzle in hard mode with %d chances left.",chances);
     } else if (win==0){
       printf("You lose.") ;
     }
    return 0;
}
