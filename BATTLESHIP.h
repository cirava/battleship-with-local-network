#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <arpa/inet.h>

int inputDirection = 0;
//0 == HORIZONTAL
//1 == VERTICAL

int currentBattleship = 0;
//5 == CARRIER
//4 == BATTLESHIP
//3 == CRUISER
//2 == SUBMARINE
//1 == DESTROYER

int networkGame = 0;
int serverSide = 0; //Server will be "Player 1"
int clientSide = 0; //Client will be "Player 2"

char ip[INET_ADDRSTRLEN];
int port = 0;

int sockD;
int servSockD;
int clientSocket;

int automatedPlacement = 0;

const int gridRows = 10;
const int gridClms = 10;

int** grid1;
int** grid2;

int** grid3;
int** grid4;

enum grid_state 
{
    noGuess, noHit, yesHit, carrier, battleship, cruiser, submarine, destroyer, noShip
};

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

int singlePlayerTeardown()
{
    //Free allocated 2D array elements first
    for (int i = 0; i < gridRows; i++)
    {
        free(grid3[i]);
        free(grid4[i]);
    }

    //Free the rest afterwards
    free(grid3);
    free(grid4);

    return 0;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//


int teardown(int** array1, int** array2)
{
    //Free allocated 2D array elements first
    for (int i = 0; i < gridRows; i++)
    {
        free(array1[i]);
        free(array2[i]);
    }

    //Free the rest afterwards
    free(array1);
    free(array2);

    singlePlayerTeardown();

    return 0;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

int makeSinglePlayerShot(char input[100], int** array, int** array2)
{
    if (array[input[0]][input[1]] == noShip)
    {
        //Return MISS
        array[input[0]][input[1]] = noHit;
        array2[input[0]][input[1]] = noHit;
        return 0;
    }
    else
    {
        //Return HIT
        array[input[0]][input[1]] = yesHit;
        array2[input[0]][input[1]] = yesHit;
        return 1;
    }
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

int getSinglePlayerShot()
{
    srand(time(0));

    int randomInt1 = arc4random_uniform(gridRows);
    int randomInt2 = arc4random_uniform(gridClms);

    char aggregatedInput[2];
    int returnValue;
    sprintf(aggregatedInput, "%c%c", (randomInt1 + 48), (randomInt2 + 48));

    returnValue = atoi(aggregatedInput);

    return returnValue;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

int singlePlayerResponse(char input[100], int** array, int** array2)
{
    printf("Single Player Response\n");
    if (array[input[0]][input[1]] == noShip)
    {
        //Return MISS
        array[input[0]][input[1]] = noHit;
        array2[input[0]][input[1]] = noHit;
        return 0;
    }
    else
    {
        //Return HIT
        array[input[0]][input[1]] = yesHit;
        array2[input[0]][input[1]] = yesHit;
        return 1;
    }
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

int singlePlayerDidWin(int** array)
{
    int noHitNoShip = 0;
    int destroyedShip = 0;
    int intactShip = 0;

    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            if (array[i][j] == noShip || array[i][j] == noHit)
            {
                noHitNoShip++;
            }
            else if (array[i][j] == yesHit)
            {
                destroyedShip++;
            }
            else
            {
                intactShip++;
            }
        }
    }

    if (intactShip == 0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

int makeMultiplayerShot(char input[100], int** array, int** array2)
{
    printf("Multiplayer Shot\n");

    int coord1 = input[0];
    int coord2 = input[1];

    char* msg[2];
    sprintf(msg,"%c%c", coord1, coord2);

    if (array[input[0]][input[1]] == noShip)
    {
        //Return MISS
        array[input[0]][input[1]] = noHit;
        array2[input[0]][input[1]] = noHit;

        if (serverSide)
        {
            send(clientSocket, &msg, 2, 0);
        }
        else if (clientSide)
        {
            send(sockD, &msg, 2, 0);
        }

        return 0;
    }
    else
    {
        //Return HIT
        array[input[0]][input[1]] = yesHit;
        array2[input[0]][input[1]] = yesHit;

        if (serverSide)
        {
            send(clientSocket, &msg, 2, 0);
        }
        else if (clientSide)
        {
            send(sockD, &msg, 2, 0);
        }

        return 1;
    }
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

void getMultiplayerShot(char* string)
{
    if (serverSide)
    {
        recv(clientSocket, string, 2, 0);
    }
    else if (clientSide)
    {
        recv(sockD, string, 2, 0);
    }

    printf("Recieved: %d%d", string[0], string[1]);

    return;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

int acceptInput(char input[100], int inputType, int** array)
{
    if(strcmp(input, "exit") == 0)
    {
        return 3;
    }

    //Take in the input through the perameter, and determine what flow to handle the input through.

    //Input string will be changed so that it can easily be handled by circumstances that need an outright integer.
    //This means that the actual characters at the end of being accepted don't mean anything amd are somewhat incoherrent, 
    //but the character indexes are the correct numbers to be properly handled by other funcs with ease.

    //inputType 0 == Handling placing multi-length battleships
    //inputType 1 == Handling placing single space battleships
    //inputType 2 == Handling valid coordinates for shots

    if(inputType == 0)
    {
        //Check to see if the initial character is a valid letter, required for a valid input
        if ((input[0] >= 'a' && input[0] <= 'j') || (input[0] >= 'A' && input[0] <= 'J'))
        {
            //Change first character to work as a valid array index when needed
            if (input[0] >= 'a' && input[0] <= 'j')
            {
                input[0] = input[0] - 97;
            }
            else if (input[0] >= 'A' && input[0] <= 'J')
            {
                input[0] = input[0] - 65;
            }

            //Check to see if the second character is a valid letter, required for a vertical placement
            if ((input[1] >= 'a' && input[1] <= 'j') || (input[1] >= 'A' && input[1] <= 'J'))
            {
                //Change second character to work as a valid array index when needed
                if (input[1] >= 'a' && input[1] <= 'j')
                {
                    input[1] = input[1] - 97;
                }
                else if (input[1] >= 'A' && input[1] <= 'J')
                {
                    input[1] = input[1] - 65;
                }

                //Check to see if the third character is a valid letter, required for a valid input
                if (input[2] >= '0' && input[2] <= '9')
                {
                    //Change third character to work as a valid array index when needed
                    input[2] = input[2] - 48;

                    //Mark as being vertical
                    inputDirection = 1;

                    //Check if there is enough space inputted
                    if (abs(input[0] - input[1]) + 1 == currentBattleship)
                    {
                        //Begin to check if area is clear
                        int areaClear = 1;

                        //Check if the movement is positive or negative, needed to determine how the check loop runs
                        if (input[0] - input[1] > 0)
                        {
                            for (int i = input[0]; i >= input[1]; i--)
                            {
                                if (array[i][input[2]] != noShip)
                                {
                                    areaClear = 0;
                                }
                            }
                        }
                        else if (input[0] - input[1] < 0)
                        {
                            for (int i = input[0]; i <= input[1]; i++)
                            {
                                if (array[i][input[2]] != noShip)
                                {
                                    areaClear = 0;
                                }
                            }
                        }

                        //Check if there was anything but noShip found after the checks
                        if (areaClear)
                        {
                            return 1;
                        }
                        else
                        {
                            if (!automatedPlacement)
                            {
                                printf("\nShip in the way of placement! Try again: ");
                            }
                            return 0;
                        }
                    }
                    else
                    {
                        if (!automatedPlacement)
                        {
                            printf("\nWrong amount of spaces! Try again: ");
                        }
                        return 0;
                    }
                }
                else
                {
                    if(!automatedPlacement)
                    {
                        printf("\nInvalid Input! Try again: ");
                    }
                    return 0;
                }
            }
            //Check to see if the second character is a valid number, required for a horizontal placement
            else if (input[1] >= '0' && input[1] <= '9')
            {
                //Change second character to work as a valid array index when needed
                input[1] = input[1] - 48;

                //Check to see if the third character is a valid letter, required for a valid input
                if (input[2] >= '0' && input[2] <= '9')
                {
                    //Change third character to work as a valid array index when needed
                    input[2] = input[2] - 48;

                    //Mark as being horizontal
                    inputDirection = 0;

                    //Check if there is enough space inputted
                    if (abs(input[1] - input[2]) + 1 == currentBattleship)
                    {
                        //Begin to check if area is clear
                        int areaClear = 1;

                        //Check if the movement is positive or negative, needed to determine how the check loop runs
                        if (input[1] - input[2] > 0)
                        {
                            for (int i = input[1]; i >= input[2]; i--)
                            {
                                if (array[input[0]][i] != noShip)
                                {
                                    areaClear = 0;
                                }
                            }
                        }
                        else if (input[1] - input[2] < 0)
                        {
                            for (int i = input[1]; i <= input[2]; i++)
                            {
                                if (array[input[0]][i] != noShip)
                                {
                                    areaClear = 0;
                                }
                            }
                        }

                        //Check if there was anything but noShip found after the checks
                        if (areaClear)
                        {
                            return 1;
                        }
                        else
                        {
                            if (!automatedPlacement)
                            {
                                printf("\nShip in the way of placement! Try again: ");
                            }
                            return 0;
                        }
                    }
                    else
                    {
                        if (!automatedPlacement)
                        {
                            printf("\nWrong amount of spaces! Try again: ");
                        }
                        return 0;
                    }
                }
                else
                {
                    if (!automatedPlacement)
                    {
                        printf("\nInvalid Input! Try again: "); 
                    }
                    return 0;
                }
            }
            //If neither of these work, the input is invalid
            else
            {
                if (!automatedPlacement)
                {
                    printf("\nInvalid Input! Try again: ");  
                }
                return 0;
            }
        }
        else
        {
            if (!automatedPlacement)
            {
               printf("\nInvalid Input! Try again: "); 
            }
            return 0;
        }
    }
    //Handle Placing a Destroyer
    else if (inputType == 1)
    {
        //Check if First Character is a Valid Letter
        if ((input[0] >= 'a' && input[0] <= 'j') || (input[0] >= 'A' && input[0] <= 'J'))
        {
            //Change First Character to Easy Indexing Int
            if (input[0] >= 'a' && input[0] <= 'j')
            {
                input[0] = input[0] - 97;
            }
            else if (input[0] >= 'A' && input[0] <= 'J')
            {
                input[0] = input[0] - 65;
            }

            //Check if Second Character is a Valid Number
            if (input[1] >= '0' && input[1] <= '9')
            {
                //Change Second Character to Easy Indexing Int
                input[1] = input[1] - 48;

                //Check if the Space is Free
                if (array[input[0]][input[1]] == noShip)
                {
                    return 1;
                }
                else
                {
                    if(!automatedPlacement)
                    {
                        printf("\nShip in way of placement! Try again: ");
                    }
                    return 0;
                }
            }
        }
        else
        {
            if (!automatedPlacement)
            {
                printf("\nInvalid Input! Try again: ");
            }

            return 0;
        }
    }
    //Handle Checking Shots
    else if(inputType == 2)
    {
        //Check if First Character is a Valid Letter
        if ((input[0] >= 'a' && input[0] <= 'j') || (input[0] >= 'A' && input[0] <= 'J'))
        {
            //Change First Character to Easy Indexing Int
            if (input[0] >= 'a' && input[0] <= 'j')
            {
                input[0] = input[0] - 97;
            }
            else if (input[0] >= 'A' && input[0] <= 'J')
            {
                input[0] = input[0] - 65;
            }

            //Check if Second Character is a Valid Number
            if (input[1] >= '0' && input[1] <= '9')
            {
                //Change Second Character to Easy Indexing Int
                input[1] = input[1] - 48;

                //Check if the Space Has a Ship
                if (array[input[0]][input[1]] != noHit)
                {
                    //Valid Input
                    return 1;
                }
                else
                {
                    //Invalid Input, Space Already Guessed
                    printf("\nSpace Already Guessed! Try again: ");
                    return 0;
                }
            }
        }
        else
        {
            printf("\nInvalid Input! Try again: ");
            return 0;
        }
    }
    //Handle Checking COM Shots
    else if (inputType == 3)
    {
        //We know both chars are a num between 0-9 if it's reached this point
        input[0] = input[0] - 48;
        input[1] = input[1] - 48;

        if (array[input[0]][input[1]] != noHit)
        {
            //Valid Input
            return 1;
        }
        else
        {
            //Invalid Input, space already guessed
            return 0;
        }
    }

    return 0;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

int updateWorld(char input[100], int inputType, int** array, int** array2)
{
    int battleshipWrite;
    //What is handled is determined by inputType
    //inputType == 0: General Battleship Placement
    //inputType == 1: Destroyer Placement
    //inputType == 2: Handling Single Player Shots
    //inputType == 3: Handling Single Player COM / Other Player Shots

    //General Battleship Placement Logic
    if (inputType == 0)
    {
        //Assign correct enum to write for each slot
        switch (currentBattleship)
        {
            case 5:
                battleshipWrite = carrier;
                break;
            case 4:
                battleshipWrite = battleship;
                break;
            case 3:
                battleshipWrite = cruiser;
                break;
            case 2:
                battleshipWrite = submarine;
                break;
        }
        
        if (inputDirection == 0) //Handling horizontal updates
        {
            //Handling Positive Placements
            if (input[1] - input[2] > 0)
            {
                for (int i = input[1]; i >= input[2]; i--)
                {
                    array[input[0]][i] = battleshipWrite;
                }
            }
            //Handling Negative Placements
            else if (input[1] - input[2] < 0)
            {
            for (int i = input[1]; i <= input[2]; i++)
                {
                    array[input[0]][i] = battleshipWrite;
                }
            }
        }
        else if (inputDirection == 1) //Handling vertical updates
        {
            //Handling Positive Placements
            if (input[0] - input[1] > 0)
            {
                for (int i = input[0]; i >= input[1]; i--)
                {
                    array[i][input[2]] = battleshipWrite;
                }
            }
            //Handling Negative Placements
            else if (input[0] - input[1] < 0)
            {
                for (int i = input[0]; i <= input[1]; i++)
                {
                    array[i][input[2]] = battleshipWrite;
                }
            }
        }
    }
    //Handling Destroyer Placement
    else if (inputType == 1)
    {
        //If we've gotten here, we know the placement is valid, so we just place it with no checks
        array[input[0]][input[1]] = destroyer;
    }
    //Handling Single Player Shots
    else if (inputType == 2)
    {
        //If we've gotten here, we know the input is valid

        if (!networkGame)
        {
            makeSinglePlayerShot(input, array, array2);
            if (singlePlayerDidWin(array))
            {
                return 1;
            }
        }
        else
        {
            makeMultiplayerShot(input, array, array2);
            if (singlePlayerDidWin(array))
            {
                return 1;
            }
        }
    }
    //Handling Single Player COM / Other Player Shots
    else if (inputType == 3)
    {
        if (networkGame == 0)
        {
            automatedPlacement = 1;

            int validInput = 0;
            
            while (!validInput)
            {
                char comInput[5];
                sprintf(comInput, "%d", getSinglePlayerShot());

                if (acceptInput(comInput, 3, array) == 1)
                {
                    singlePlayerResponse(comInput, array, array2);
                    validInput = 1;
                }
            }

            if (singlePlayerDidWin(array))
            {
                return 1;
            }

            automatedPlacement = 0;
        }
        else
        {
            char otherInput[2];
            sleep(2);
            getMultiplayerShot(otherInput);
            singlePlayerResponse(otherInput, array, array2);

            if (singlePlayerDidWin(array))
            {
                return 1;
            }
        }
    }

    return 0;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

int displayGrid(int** array)
{
    //Top guide, print regularly
    printf("\n    0   1   2   3   4   5   6   7   8   9   \n");

    //Rest of the grid done in this loop
    for(int i = 0; i < gridRows; i++)
    {
        printf("\n");
        
        //Take the int of the current loop to figure out what letter row we're on, then print to start
        char printChar = i + 65;
        printf("%c   ", printChar);

        //Nested loop, go through every element of this part of the 2D array, and check which enum it's assigned to print
        for(int j = 0; j < 10; j++)
        {
            switch(array[i][j])
            {
                case noGuess:
                    printf("•   ");
                    break;
                case noHit:
                    printf("O   ");
                    break;
                case yesHit:
                    printf("X   ");
                    break;
                case carrier:
                    printf("CA  ");
                    break;
                case battleship:
                    printf("BS  ");
                    break;
                case cruiser:
                    printf("CR  ");
                    break;
                case submarine:
                    printf("SM  ");
                    break;
                case destroyer:
                    printf("DR  ");
                    break;
                case noShip:
                    printf("~   ");
                    break;
            }
        }
        
        //Go to new line, doubled up at the top to leave ample spacing for readability
        printf("\n");
    }

    return 0;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

int populateArray(int** array)
{
    for(int i = 0; i < gridRows; i++)
    {
        for(int j = 0; j < gridClms; j++)
        {
            array[i][j] = noShip;
        }
    }

    return 0;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

int setupMultiPlayer()
{
    grid3 = malloc(gridRows * gridClms * sizeof(int));
    grid4 = malloc(gridRows * gridClms * sizeof(int));

    for (int i = 0; i < gridRows; i++)
    {
        grid3[i] = malloc(gridClms * sizeof(int));
        grid4[i] = malloc(gridClms * sizeof(int));
    }

    populateArray(grid3);
    populateArray(grid4);

    return 0;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

int setupSinglePlayer()
{
    automatedPlacement = 1;

    grid3 = malloc(gridRows * gridClms * sizeof(int));
    grid4 = malloc(gridRows * gridClms * sizeof(int));

    for (int i = 0; i < gridRows; i++)
    {
        grid3[i] = malloc(gridClms * sizeof(int));
        grid4[i] = malloc(gridClms * sizeof(int));
    }

    populateArray(grid3);
    populateArray(grid4);

    srand(time(0));

    int randYesNo;
    int inputInt1;
    int inputInt2;
    int inputInt3;

    for(int i = 5; i > 0; i--)
    {
        currentBattleship = i;

        //Handle placing a destroyer
        if (i == 1)
        {
            int validShipPlacement = 0;

            //Start a loop that won't end until a valid input is generated
            while (!validShipPlacement)
            {
                inputInt1 = arc4random_uniform(gridRows + 1);
                inputInt2 = arc4random_uniform(gridClms + 1);

                //Aggregate all randomly generated numbers to (hopefully) create a valid input, if it fails it will loop back over and try again until it's valid
                char aggregatedInput[5];
                sprintf(aggregatedInput, "%c%c", (inputInt1 + 65), (inputInt2 + 48));

                if (acceptInput(aggregatedInput, 1, grid3))
                {
                    updateWorld(aggregatedInput, 1, grid3, grid4);
                    validShipPlacement = 1;
                }
            }
        }
        else
        {
            randYesNo = arc4random_uniform(2);

            //Place a random horizontal ship
            if (randYesNo == 0)
            {
                inputDirection = 0;

                int validShipPlacement = 0;

                //Start a loop that won't end until a valid input is generated
                while (!validShipPlacement)
                {
                    //Generate two numbers 0-9
                    inputInt1 = arc4random_uniform(gridRows);
                    inputInt2 = arc4random_uniform(gridClms);
                    
                    //If the initial point is further in than the length of the ship, choose which direction to expand out
                    if (inputInt2 >= i)
                    {
                        randYesNo = arc4random_uniform(2);

                        if (randYesNo == 0)
                        {
                            inputInt3 = inputInt2 - (i - 1);
                        }
                        else if (randYesNo == 1)
                        {
                            inputInt3 = inputInt2 + (i - 1);
                        }
                    }
                    //If the initial point is not far enough in for both sides to be a valid length, default to only one method of building off the initial point
                    else
                    {
                        inputInt3 = inputInt2 + (i - 1);
                    }

                    //Aggregate all randomly generated numbers to (hopefully) create a valid input, if it fails it will loop back over and try again until it's valid
                    char aggregatedInput[5];
                    sprintf(aggregatedInput, "%c%c%c", (inputInt1 + 65), (inputInt2 + 65), (inputInt3 + 48));

                    if (acceptInput(aggregatedInput, 0, grid3))
                    {
                        updateWorld(aggregatedInput, 0 , grid3, grid4);
                        validShipPlacement = 1;
                    }
                }
            }
            //Place a random vertical ship
            else if (randYesNo == 1)
            {
                inputDirection = 1;

                int validShipPlacement = 0;

                while (!validShipPlacement)
                {
                    //Generate a number 0-9
                    inputInt1 = arc4random_uniform(gridRows);
                    inputInt3 = arc4random_uniform(gridClms);

                    //If the initial point is further in than the length of the ship, choose which direction to expand out
                    if (inputInt1 >= i)
                    {
                        randYesNo = arc4random_uniform(2);

                        if (randYesNo == 0)
                        {
                            inputInt2 = inputInt1 - (i - 1);
                        }
                        else if (randYesNo == 1)
                        {
                            inputInt2 = inputInt1 + (i - 1);
                        }
                    }
                    //If the initial point is not far enough in for both sides to be a valid length, default to only one method of building off the initial point
                    else
                    {
                        inputInt2 = inputInt1 + (i - 1);
                    }

                    //Aggregate all randomly generated numbers to (hopefully) create a valid input, if it fails it will loop back over and try again until it's valid
                    char aggregatedInput[5];
                    sprintf(aggregatedInput, "%c%c%c", (inputInt1 + 65), (inputInt2 + 48), (inputInt3 + 48));

                    if (acceptInput(aggregatedInput, 0, grid3))
                    {
                        updateWorld(aggregatedInput, 0 , grid3, grid4);
                        validShipPlacement = 1;
                    }
                }
            }
        }
    }

    automatedPlacement = 0;

    return 0;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

int init()
{
    grid1 = malloc(gridRows * gridClms * sizeof(int));
    grid2 = malloc(gridRows * gridClms * sizeof(int));

    for (int i = 0; i < gridRows; i++)
    {
        grid1[i] = malloc(gridClms * sizeof(int));
        grid2[i] = malloc(gridClms * sizeof(int));
    }

    populateArray(grid1);
    populateArray(grid2);

    if (!networkGame)
    {
        setupSinglePlayer();
    }
    else
    {
        setupMultiPlayer();
    }

    printf("Welcome to Cirava's Battleship!\nPlease place your ships on this empty grid:\n\n");

    displayGrid(grid1);

    return 0;
}