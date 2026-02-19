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
                }     else {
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
    // TODO: Complete this part
}

/* 
    isLockBoard() determines if the input gameBoard contains a locked cell.
    If there is a locked cell, it prints a locked cell and returns 1.
    It returns 0 if the game board is free of locked cell
    Hint: loop through all empty cell and use checkFillable to aid in checking the cell.
    */
int isLockBoard(int gameBoard[][9]){
    // TODO: Complete this part
}


/* * Part 2: Save and Load* */
// the savePuzzle function saves the gameBoard and solution to the file "saveGame.txt"
// You may add parameter to this function, e.g, the file to save.
// The program returns 1 if it successfully saves the file, and 0 otherwise.
int savePuzzle(int gameBoard[][9], int sol[][9]){
    // TODO: Complete this part
}

// the loadPuzzle function load the gameBoard and solution from the file "saveGame.txt"
// You may add parameter to this function, e.g, the file to load.
// The program returns 1 if it successfully loads the file, and 0 otherwise.
int loadPuzzle(int gameBoard[][9], int sol[][9]){
    // TODO: Complete this part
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
    int myPuzzle[9][9]={
        {5,0,0,0,6,3,4,0,0},
        {0,0,0,7,0,0,0,0,0},
        {1,0,0,0,5,0,8,3,0},
        {0,0,0,0,1,8,0,0,7},
        {0,0,6,9,0,0,0,0,0},
        {0,4,3,0,0,0,9,0,0},
        {0,0,0,0,0,0,0,0,0},
        {0,0,0,0,7,0,0,2,0},
        {3,2,0,6,4,0,5,0,0}
    };
    // The solution
    int mySolution[9][9] = {
        {5,9,8,1,6,3,4,7,2},
        {6,3,2,7,8,4,1,5,9},
        {1,7,4,2,5,9,8,3,6},
        {2,5,9,4,1,8,3,6,7},
        {8,1,6,9,3,7,2,4,5},
        {7,4,3,5,2,6,9,8,1},
        {4,6,5,8,9,2,7,1,3},
        {9,8,1,3,7,5,6,2,4},
        {3,2,7,6,4,1,5,9,8}
    };
    // Game Board
    int gameBoard[9][9];

    // gameMode: {0: Easy  1: Hard}
    // chances is the no. of chances in hard mode
    // hintCount stores the no. of hint used.
    int gameMode, chances = 3, hintCount = 0;

    // store x, y coordinate of a cell
    int x, y;

    // number will store the puzzle ID (player's puzzle selection)
    int number;

    // Create YOUR local variables
    /* Initialize the local variables */
    int win = 0, validIn = 0, inputValid = 0;
    int check = 0;
    printSolution(myPuzzle,mySolution);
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