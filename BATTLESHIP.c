#include "BATTLESHIP.h"

int singlePlayerGame()
{
    //SINGPLAYER PHASE 1:
    //Handle placing battleships
    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
    for (int i = 0; i < 5; i++)
    {
        printf("\n\nTo place a ship horizontally, type the row and then the two collumns you want the ship to span\nExample With 3 Long Ship: A14\n");
        printf("To place a ship vertically, type the rows you want the ship to span and then the collumn\nExample With 3 Long Ship: AC1\n");

        if (i == 0) // Place the CARRIER, 5 spaces long
        {
            currentBattleship = 5;
            printf("PLACE YOUR CARRIER (5 spaces): ");
            char input[100];
            int inputLoop = 1;
            while (inputLoop)
            {
                fgets(input, 10, stdin);
                if (acceptInput(input, 0,  grid1))
                {
                    inputLoop = 0;
                }
            }
            updateWorld(input, 0, grid1, grid2);
            displayGrid(grid1);
        }
        else if (i == 1) // Place the BATTLESHIP, 4 spaces long
        {
            currentBattleship = 4;
            printf("PLACE YOUR BATTLESHIP (4 spaces): ");
            char input[100];
            int inputLoop = 1;
            while (inputLoop)
            {
                fgets(input, 10, stdin);
                if (acceptInput(input, 0,  grid1))
                {
                    inputLoop = 0;
                }
            }
            updateWorld(input, 0, grid1, grid2);
            displayGrid(grid1);
        }
        else if (i == 2) // Place the CRUISER, 3 spaces long
        {
            currentBattleship = 3;
            printf("PLACE YOUR CRUISER (3 spaces): ");
            char input[100];
            int inputLoop = 1;
            while (inputLoop)
            {
                fgets(input, 10, stdin);
                if (acceptInput(input, 0,  grid1))
                {
                    inputLoop = 0;
                }
            }
            updateWorld(input, 0, grid1, grid2);
            displayGrid(grid1);
        }
        else if (i == 3) // Place the SUBMARINE, 2 spaces long
        {
            currentBattleship = 2;
            printf("PLACE YOUR SUBMARINE (2 spaces): ");
            char input[100];
            int inputLoop = 1;
            while (inputLoop)
            {
                fgets(input, 10, stdin);
                if (acceptInput(input, 0,  grid1))
                {
                    inputLoop = 0;
                }
            }
            updateWorld(input, 0, grid1, grid2);
            displayGrid(grid1);
        }
        else if (i == 4) // Place the DESTROYER, 1 space long, FINAL LOOP
        {
            currentBattleship = 1;
            printf("PLACE YOUR DESTROYER (1 space, place directly, example as in A4): ");
            char input[100];
            int inputLoop = 1;
            while (inputLoop)
            {
                fgets(input, 10, stdin);
                if (acceptInput(input, 1,  grid1))
                {
                    inputLoop = 0;
                }
            }
            updateWorld(input, 1, grid1, grid2);
            displayGrid(grid1);
        }
    }

    //SINGLEPLAYER PHASE 2:
    //Handle Main Game Loop
    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
    int gameLoop = 1;

    while(gameLoop)
    {
        //MOVEMENT 1: PLAYER INPUT
        printf("\nCHOOSE A SPACE TO FIRE (1 space, example as in A4): ");
        char input[100];
        int inputLoop = 1;
        while (inputLoop)
        {
            fgets(input, 10, stdin);
            //Checking COM Array (grid3) for a valid shot (inputType = 2) from player input (input)
            if (acceptInput(input, 2, grid3))
            {
                //Checking COM Array (grid3) for hit (input) + (inputType = 2), updating hit/miss array for player (grid2)
                //Additionally, the IF statement always checks if this move results in a game ending scenario
                if(updateWorld(input, 2, grid3, grid2))
                {
                    //Computer Lost!
                    printf("\nYou win!\n");
                    gameLoop = 0;
                }
                inputLoop = 0;
                //Display player's hit/miss matrix
                displayGrid(grid2);
            }
        }

        //IF statement is here to handle if the player wins and the latter half of the loop still runs
        //If the player wins, this code will NOT run, and the loop will finish
        if (gameLoop)
        {
            //MOVEMENT 2: COMPUTER INPUT
            printf("\nCOMPUTER MAKES A SHOT...\n");

            //Input has no bearing on this function, COM making move (inputType = 3), checking player grid for hit (grid1), updating COM hit/miss matrix (grid4)
            //Additionally, the IF statement always checks if this move results in a game ending scenario
            if (updateWorld(input, 3, grid1, grid4))
            {
                //Player Lost!
                printf("\nYou lose!\n");
                gameLoop = 0;
            }

            displayGrid(grid4);
        }
    }

    teardown(grid1, grid2);

    return 0;
}

int multiplayerGame()
{
    //MULTIPLAYER PHASE 1:
    //Ship placement proccess, will take turns turns between players
    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
    if (serverSide)
    {
        for (int i = 0; i < 5; i++)
        {
            printf("\n\nTo place a ship horizontally, type the row and then the two collumns you want the ship to span\nExample With 3 Long Ship: A14\n");
            printf("To place a ship vertically, type the rows you want the ship to span and then the collumn\nExample With 3 Long Ship: AC1\n");

            if (i == 0) // Place the CARRIER, 5 spaces long
            {
                currentBattleship = 5;

                printf("PLACE YOUR CARRIER (5 spaces): ");
                char input[100];
                int inputLoop = 1;
                while (inputLoop)
                {
                    fgets(input, 10, stdin);
                    if (acceptInput(input, 0,  grid1))
                    {
                        inputLoop = 0;
                    }
                }
                updateWorld(input, 0, grid1, grid2);
                displayGrid(grid1);
            }
            else if (i == 1) // Place the BATTLESHIP, 4 spaces long
            {
                currentBattleship = 4;

                printf("PLACE YOUR BATTLESHIP (4 spaces): ");
                char input[100];
                int inputLoop = 1;
                while (inputLoop)
                {
                    fgets(input, 10, stdin);
                    if (acceptInput(input, 0,  grid1))
                    {
                        inputLoop = 0;
                    }
                }
                updateWorld(input, 0, grid1, grid2);
                displayGrid(grid1);
            }
            else if (i == 2) // Place the CRUISER, 3 spaces long
            {
                currentBattleship = 3;

                printf("PLACE YOUR CRUISER (3 spaces): ");
                char input[100];
                int inputLoop = 1;
                while (inputLoop)
                {
                    fgets(input, 10, stdin);
                    if (acceptInput(input, 0,  grid1))
                    {
                        inputLoop = 0;
                    }
                }
                updateWorld(input, 0, grid1, grid2);
                displayGrid(grid1);
            }
            else if (i == 3) // Place the SUBMARINE, 2 spaces long
            {
                currentBattleship = 2;

                printf("PLACE YOUR SUBMARINE (2 spaces): ");
                char input[100];
                int inputLoop = 1;
                while (inputLoop)
                {
                    fgets(input, 10, stdin);
                    if (acceptInput(input, 0,  grid1))
                    {
                        inputLoop = 0;
                    }
                }
                updateWorld(input, 0, grid1, grid2);
                displayGrid(grid1);
            }
            else if (i == 4) // Place the DESTROYER, 1 space long, FINAL LOOP
            {
                currentBattleship = 1;

                printf("PLACE YOUR DESTROYER (1 space, place directly, example as in A4): ");
                char input[100];
                int inputLoop = 1;
                while (inputLoop)
                {
                    fgets(input, 10, stdin);
                    if (acceptInput(input, 1,  grid1))
                    {
                        inputLoop = 0;
                    }
                }
                updateWorld(input, 1, grid1, grid2);
                displayGrid(grid1);
            }
        }

        printf("\nWaitng for Player 2 to finish placement...\n");
        int temp = 1;
        send(clientSocket, &temp, sizeof(temp), 0);
        recv(clientSocket, &temp, sizeof(temp), 0);

        //Sending Full Grid Data to Player 2
        for(int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                send(clientSocket, &grid1[i][j], sizeof(grid1[i][j]), 0);
                int recData;
                recv(clientSocket, &recData, sizeof(int), 0);

                grid3[i][j] = recData;
            }
        }
    }
    else if (clientSide)
    {
        for (int i = 0; i < 5; i++)
        {
            printf("\n\nTo place a ship horizontally, type the row and then the two collumns you want the ship to span\nExample With 3 Long Ship: A14\n");
            printf("To place a ship vertically, type the rows you want the ship to span and then the collumn\nExample With 3 Long Ship: AC1\n");

            if (i == 0) // Place the CARRIER, 5 spaces long
            {
                currentBattleship = 5;

                printf("PLACE YOUR CARRIER (5 spaces): ");
                char input[100];
                int inputLoop = 1;
                while (inputLoop)
                {
                    fgets(input, 10, stdin);
                    if (acceptInput(input, 0,  grid1))
                    {
                        inputLoop = 0;
                    }
                }
                updateWorld(input, 0, grid1, grid2);
                displayGrid(grid1);
            }
            else if (i == 1) // Place the BATTLESHIP, 4 spaces long
            {
                currentBattleship = 4;

                printf("PLACE YOUR BATTLESHIP (4 spaces): ");
                char input[100];
                int inputLoop = 1;
                while (inputLoop)
                {
                    fgets(input, 10, stdin);
                    if (acceptInput(input, 0,  grid1))
                    {
                        inputLoop = 0;
                    }
                }
                updateWorld(input, 0, grid1, grid2);
                displayGrid(grid1);
            }
            else if (i == 2) // Place the CRUISER, 3 spaces long
            {
                currentBattleship = 3;

                printf("PLACE YOUR CRUISER (3 spaces): ");
                char input[100];
                int inputLoop = 1;
                while (inputLoop)
                {
                    fgets(input, 10, stdin);
                    if (acceptInput(input, 0,  grid1))
                    {
                        inputLoop = 0;
                    }
                }
                updateWorld(input, 0, grid1, grid2);
                displayGrid(grid1);
            }
            else if (i == 3) // Place the SUBMARINE, 2 spaces long
            {
                currentBattleship = 2;

                printf("PLACE YOUR SUBMARINE (2 spaces): ");
                char input[100];
                int inputLoop = 1;
                while (inputLoop)
                {
                    fgets(input, 10, stdin);
                    if (acceptInput(input, 0,  grid1))
                    {
                        inputLoop = 0;
                    }
                }
                updateWorld(input, 0, grid1, grid2);
                displayGrid(grid1);
            }
            else if (i == 4) // Place the DESTROYER, 1 space long, FINAL LOOP
            {
                currentBattleship = 1;

                printf("PLACE YOUR DESTROYER (1 space, place directly, example as in A4): ");
                char input[100];
                int inputLoop = 1;
                while (inputLoop)
                {
                    fgets(input, 10, stdin);
                    if (acceptInput(input, 1,  grid1))
                    {
                        inputLoop = 0;
                    }
                }
                updateWorld(input, 1, grid1, grid2);
                displayGrid(grid1);
            }
        }

        printf("\nWaitng for Player 1 to finish placement...\n");
        int temp = 2;
        send(sockD, &temp, sizeof(temp), 0);
        recv(sockD, &temp, sizeof(temp), 0);

        //Sending Full Grid Data to Player 1
        for(int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                send(sockD, &grid1[i][j], sizeof(grid1[i][j]), 0);
                int recData;
                recv(sockD, &recData, sizeof(int), 0);

                grid3[i][j] = recData;
            }
        }
    }

    //MULTIPLAYER PHASE 2:
    //Handle Main Game Loop
    int gameLoop = 1;

    if (serverSide)
    {
        while(gameLoop)
        {
            //MOVEMENT 1: PLAYER 1 INPUT
            printf("\nCHOOSE A SPACE TO FIRE (1 space, example as in A4): ");
            char input[100];
            int inputLoop = 1;
            while (inputLoop)
            {
                fgets(input, 10, stdin);
                //Checking COM Array (grid3) for a valid shot (inputType = 2) from player input (input)
                if (acceptInput(input, 2, grid3))
                {
                    //Checking PLAYER 2 Array (grid3) for hit (input) + (inputType = 2), updating hit/miss array for PLAYER 1 (grid2)
                    //Additionally, the IF statement always checks if this move results in a game ending scenario
                    if(updateWorld(input, 2, grid3, grid2))
                    {
                        //PLAYER 1 Wins!
                        printf("\nPlayer 1, YOU WIN!\n");
                        gameLoop = 0;
                    }
                    inputLoop = 0;
                    //Display PLAYER 1's hit/miss matrix
                    displayGrid(grid2);
                }
            }

            //IF statement is here to handle if PLAYER 1 wins and the latter half of the loop still runs
            //If PLAYER 1 wins, this code will NOT run, and the loop will finish
            if (gameLoop)
            {
                //MOVEMENT 2: PLAYER 2 INPUT
                printf("\nWaiting for Player 2 to fire...\n");

                //Input has no bearing on this function, PLAYER 2 making move (inputType = 3), checking PLAYER 1 grid for hit (grid1), updating COM hit/miss matrix (grid4)
                //Additionally, the IF statement always checks if this move results in a game ending scenario
                if (updateWorld(NULL, 3, grid1, grid4))
                {
                    //PLAYER 2 Wins!
                    printf("\nPlayer 1, YOU LOSE!\n");
                    gameLoop = 0;
                }

                //Display PLAYER 2's hit/miss matrix
                displayGrid(grid4);
            }
        }
    }
    else if (clientSide)
    {
        while(gameLoop)
        {
            //MOVEMENT 1: PLAYER 1 INPUT
            printf("\nWaiting for Player 1 to fire...\n");

            //Input has no bearing on this function, COM making move (inputType = 3), checking player grid for hit (grid1), updating COM hit/miss matrix (grid4)
            //Additionally, the IF statement always checks if this move results in a game ending scenario
            if (updateWorld(NULL, 3, grid1, grid4))
            {
                //Player Lost!
                printf("\nPlayer 2, YOU LOSE!\n");
                gameLoop = 0;
            }

            displayGrid(grid4);

            //MOVEMENT 2: PLAYER 2 INPUT
            //IF statement is here to handle if the player wins and the latter half of the loop still runs
            //If the player wins, this code will NOT run, and the loop will finish
            if (gameLoop)
            {
                printf("\nCHOOSE A SPACE TO FIRE (1 space, example as in A4): ");
                char input[100];
                int inputLoop = 1;
                while (inputLoop)
                {
                    fgets(input, 10, stdin);
                    //Checking COM Array (grid3) for a valid shot (inputType = 2) from player input (input)
                    if (acceptInput(input, 2, grid3))
                    {
                        //Checking COM Array (grid3) for hit (input) + (inputType = 2), updating hit/miss array for player (grid2)
                        //Additionally, the IF statement always checks if this move results in a game ending scenario
                        if(updateWorld(input, 2, grid3, grid2))
                        {
                            //Computer Lost!
                            printf("\nPlayer 2, YOU WIN!\n");
                            gameLoop = 0;
                        }
                        inputLoop = 0;
                        //Display player's hit/miss matrix
                        displayGrid(grid2);
                    }
                }
            }
        }
    }
    
    teardown(grid1, grid2);
    return 0;
}
int main(int argc, char *argv[])
{
    //Initialize grids and give initial message
    //init();

    if (argc == 1)
    {
        init();
        singlePlayerGame();
    }
    else if (argc == 2)
    {
        networkGame = 1;
        serverSide = 1;

        servSockD = socket(AF_INET, SOCK_STREAM, 0);
        
        struct sockaddr_in servAddr;

        servAddr.sin_family = AF_INET;
        servAddr.sin_port = atoi(argv[1]);
        servAddr.sin_addr.s_addr = INADDR_ANY;

        if (servAddr.sin_port > 65535 || servAddr.sin_port < 1024)
        {
            printf("Invalid Port. Input anything between 1024 - 65535\n");
            return 0;
        }

        bind(servSockD, (struct sockaddr*)&servAddr, sizeof(servAddr));

        inet_ntop(AF_INET, &servAddr.sin_addr, ip, sizeof(ip));

        printf("IP Address: %s\nPort: %s\n", ip, argv[1]);
        printf("\nWaiting for client connection...\n");
        
        listen(servSockD, 1);

        clientSocket = accept(servSockD, NULL, NULL);

        printf("Client connected successfully!\n");

        init();
        multiplayerGame();
    }
    else if (argc == 3)
    {
        networkGame = 1;
        clientSide = 1;

        sockD = socket(AF_INET, SOCK_STREAM, 0);

        struct sockaddr_in servAddr;

        servAddr.sin_family = AF_INET;
        servAddr.sin_port = atoi(argv[2]);
        servAddr.sin_addr.s_addr = atoi(argv[1]);

        int connectionStatus = connect(sockD, (struct sockaddr*)&servAddr, sizeof(servAddr));

        if (connectionStatus == -1)
        {
            printf("Connection failed. Try checking your command line input or the status of the server.\n");
            return 0;
        }
        else
        {
            printf("Connection to server successful!\n");
        }
        
        init();
        multiplayerGame();
    }

    return 0;
}