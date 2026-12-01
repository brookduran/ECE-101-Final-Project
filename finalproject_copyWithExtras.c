//Brooklynn Bluto
//7 Dec 2026

/*
	THIS IS THE EXPERIMENTAL VERSION
	THIS VERSION IS TO BE MODIFIED TO ADD EXTRA FUNCTIONS
	FOR EXTRA CREDIT INCLUDING:

	RANDOM MAP GENERATION
	LIVES
	HINTS
	RADAR

*/

/*

    EXTRA CREDIT:
    (must be fully functioning for any extra credit pts)


	@@@@@@@@@ COMPLETE @@@@@@@@@@

        a) (4 points) Random placement of treasures and traps
            When the game starts, the program must randomly place all four treasures with the
            following policies:
                
                - The entire treasures and traps must remain inside the 10 × 10 board.
                - All Treasures and Traps cannot overlap.
                - The program must randomly choose horizontal or vertical orientation.
                - Every occupied location must be stored in the corresponding Treasure struct.
                - If a randomly generated position is invalid, the program must try another position.
        
	@@@@@@@@@ COMPLETE @@@@@@@@@@

        b) (2 points) Lives
            The player starts a game with 3 lives.
            If the player discovers a Trap, it costs one life. When
            number of lives reaches 0, the game is over

	@@@@@@@@@ INCOMPLETE @@@@@@@@@@

        c) (2 points) Direction Hint
            Give the player a hint on which direction the nearest undiscovered treasure is. 
            Possible directions are NORTH (top of the map), SOUTH, EAST (on the right side of the map),
            WEST, NORTH-EAST, NORTH-WEST, SOUTH-EAST SOUTH-WEST.

	@@@@@@@@@ INCOMPLETE @@@@@@@@@@

        d) (4 points) Treasure Radar
            Indicate whether a treasure is within a certain distance.
            
                Because treasures occupy multiple cells,
                the radar should calculate the distance to the
                nearest undiscovered cell of any treasure.
                the radar does not identify the treasure's name, its exact location, its size, or the direction

                The distance is calculated using Manhattan distance which is
                    distance = |playerRow – treasureRow| + |playerCol – treasureCol|
*/

/*
    Algorithm

    will need - 

        int xx = rand() % 3 + 1; for choosing map 1,2, or 3 
        (will return 1,2, or 3)


        treasure struct (must use given)

        display map function -  INCOMPLETE
		~~ display welcome function - COMPLETE
        display game-over function - INCOMPLETE
        ~~ display status function -  COMPLETE
        choose/generate map function -  INCOMPLETE
        discover coordinate function -  INCOMPLETE
        activate trap function -  INCOMPLETE
            include life deduction
        activate treasure function -  INCOMPLETE
        activate hint function -  INCOMPLETE
        take in coords function -  INCOMPLETE
            takes in the coords,
            checks if they're in bounds,
            checks if they're already discovered,
            calls the necessary functions based on what's found
        

        2D array for game board:
        !!!!One 2D array for the full map!!!!
        !!!!One 2D array for the players discoveries!!!
            10 x 10
            a symbol for an "undiscovered" cell - .
            a symbol for "investigated but empty" cell - O

        1D array for treasure
            
			[0,1,2,3,4,5,6]
			[G,S,A,D,T,T,T]

            I think I'll also have one full treasure array
            and one "discovered" treasure array


    map:
        10 x 10 (100 cells)

        Undiscovered Map
        
            0   1   2   3   4   5   6   7   8   9
          |---------------------------------------|
        0 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        1 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        2 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        3 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        4 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        5 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        6 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        7 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        8 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        9 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        

        Map 1 (given)

            0   1   2   3   4   5   6   7   8   9
          |---------------------------------------|
        0 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        1 | . | . | G | G | . | . | T | . | . | . |
          |---------------------------------------|
        2 | . | . | . | . | . | . | . | A | . | . |
          |---------------------------------------|
        3 | . | T | . | . | . | . | . | A | . | . |
          |---------------------------------------|
        4 | . | . | S | . | . | . | . | A | . | . |
          |---------------------------------------|
        5 | . | . | S | . | T | . | . | A | . | . |
          |---------------------------------------|
        6 | . | . | S | . | . | . | . | . | . | . |
          |---------------------------------------|
        7 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        8 | . | . | . | D | D | D | D | . | . | . |
          |---------------------------------------|
        9 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|

        - Golden Idol (G) are at cell (1,2) and (1,3)
        - Silver Chest (S) are at cell (4,2), (5,2), (6,2)
        - Ancient Artifact (A) are at cell (2,7), (3,7), (4,7), (5,7)
        - Diamond Vault (D) are at cell (8,3), (8,4), (8,5), (8,6)
        - Trap (T) is at cell (1,6)
        - Trap (T) is at cell (3,1)
        - Trap (T) is at cell (5,4)

        !!TO MAKE!! Map 2

            0   1   2   3   4   5   6   7   8   9
          |---------------------------------------|
        0 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        1 | . | . | . | . | . | . | . | T | . | . |
          |---------------------------------------|
        2 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        3 | . | T | S | S | S | . | . | . | . | . |
          |---------------------------------------|
        4 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        5 | . | . | . | . | . | T | . | . | . | . |
          |---------------------------------------|
        6 | . | G | . | . | . | D | . | . | . | . |
          |---------------------------------------|
        7 | . | G | . | . | . | D | . | . | . | . |
          |---------------------------------------|
        8 | . | . | . | . | . | D | A | A | A | A |
          |---------------------------------------|
        9 | . | . | . | . | . | D | . | . | . | . |
          |---------------------------------------|

		- Golden Idol (G) are at cell (6,1) and (7,1)
        - Silver Chest (S) are at cell (3,2), (3,3), (3,4)
        - Ancient Artifact (A) are at cell (8,6), (8,7), (8,8), (8,9)
        - Diamond Vault (D) are at cell (6,5), (7,5), (8,5), (9,5)
        - Trap (T) is at cell (3,1)
        - Trap (T) is at cell (1,7)
        - Trap (T) is at cell (5,5)

        !!TO MAKE!! Map 3

            0   1   2   3   4   5   6   7   8   9
          |---------------------------------------|
        0 | . | . | . | . | . | . | . | . | . | G |
          |---------------------------------------|
        1 | . | . | . | . | . | . | . | . | . | G |
          |---------------------------------------|
        2 | . | T | . | D | D | D | D | . | . | . |
          |---------------------------------------|
        3 | . | . | . | . | . | . | . | . | T | . |
          |---------------------------------------|
        4 | . | . | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        5 | . | S | . | . | . | . | . | . | . | . |
          |---------------------------------------|
        6 | . | S | . | . | . | A | . | . | . | . |
          |---------------------------------------|
        7 | . | S | . | . | . | A | . | . | . | . |
          |---------------------------------------|
        8 | . | . | . | . | T | A | . | . | . | . |
          |---------------------------------------|
        9 | . | . | . | . | . | A | . | . | . | . |
          |---------------------------------------|

		- Golden Idol (G) are at cell (0,9) and (1,9)
        - Silver Chest (S) are at cell (5,1), (6,1), (7,1)
        - Ancient Artifact (A) are at cell (6,5), (7,5), (8,5), (9,5)
        - Diamond Vault (D) are at cell (2,3), (2,4), (2,5), (2,6)
        - Trap (T) is at cell (8,4)
        - Trap (T) is at cell (2,1)
        - Trap (T) is at cell (3,8)

        treasure:
            Treasure must occupy consecutive cells | or - but not / or \

            Treasure/Trap       Symbol  Size     Value
            Golden Idol         G       2 cells  100 pts
            Silver Chest        S       3 cells  150 pts
            Ancient Artifact    A       4 cells  200 pts
            Diamond Vault       D       4 cells  200 pts
            Trap                T       1 cell   -50 pts
            Trap                T       1 cell   -50 pts
            Trap                T       1 cell   -50 pts

        Rules:

            @ Start - Score: 0, Moves: 25
            Player selects 1 location per move
                cannot be out of bound
            Valid move investigates one unexplored cell
                a location CANNOT be investigated twice
            Empty cell earns 0 pts
            Treaure cell reveals part of treasure, but
                doesn't award the full treasure value
                until it's fully discovered
            Games ends when - 
                a) player quits (enters -1 for row and column)
                b) used up all 25 moves
                c) finds all 4 treasures

            When game ends, results and hidden map are displayed.
        
        Accepted Input:

            0-9 for row
            0-9 for column
            or -1 for row AND column to quit
                but if only one of them is -1,
                out of bounds
            
            if out of bounds,
                don't subtract a move,
                enter a new value

            if the entered value is already discovered,
                error message,
                don't subtract move,
                enter new value

*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

typedef struct Treasure_s{
    char name[30];
    char symbol;
    int size; //number of cells used for the treasure or trap
    int value; //points for each treasure or trap
    int row[4]; //location (row) of the cells for the treasure or trap
    int col[4]; //location (column) of the cells for the treasure or trap
    int discoveredCells; //number of cells that the player has discovered so far
    int complete; //used when the entire treasure or trap is discovered
} Treasure;

/*
    display map function -  COMPLETE
    display game-over function - COMPLETE
    display status function -  COMPLETE
    choose/generate map function -  COMPLETE
    discover coordinate function -  COMPLETE
        takes in the coords,
        checks if they're in bounds,
        checks if they're already discovered,
        calls the necessary functions based on what's found
    activate trap function -  COMPLETE
        include life deduction
    activate treasure function -  COMPLETE
    activate hint function -  INCOMPLETE
*/
void display_welcome ();
void display_stats (int score, int moves_remaining, int hints_remaining, int lives, int radarAttempts);
void display_menu ();
void display_map (char map[10][10]);
void display_game_over (char full_map[10][10], Treasure all_treasures[7], int score, int moves, int hints, int lives, int quit);
int is_game_over(Treasure all_treasures[7], int moves, int lives);
void generate_map (int num, char map[10][10], Treasure all_treasures[7]);
void generate_empty_map (char map[10][10]);
void discover_coordinate (int x, int y, char full_map[10][10], char player_map[10][10], Treasure all_treasures[7], int* valid, int* score, int* moves, int* lives);
void activate_trap (int x, int y, char full_map[10][10], char player_map[10][10], Treasure all_treasures[], int* score, int* moves, int* lives);
void activate_treasure (int x, int y, char full_map[10][10], char player_map[10][10], Treasure all_treasures[], int* score, int* moves);
void activate_hint (int playerX, int playerY, char player_map[10][10], Treasure all_treasures[7], int* hints_left);
void activate_empty(int x, int y, char player_map[10][10], int* score, int* moves);
void activate_radar(int playerX, int playerY, char player_map[10][10], Treasure all_treasures[7], int* radarAttempts);
void findNearestTreasure(int playerX, int playerY, int* returnX, int* returnY, int* returnDistance, char player_map[10][10], Treasure all_treasures[7]);

int main(void) {

    // initiallize random numbers
    srand(time(NULL)); 

	rand(); // trying to see if this helps

	int randomNum = rand() % 3 + 1;

    // initialize board
	char full_map[10][10];
	char player_map[10][10];
    // initialize treasures
	Treasure all_treasures[7];
    // randomly place treasures (or generate map)

	generate_empty_map(player_map);

	// generate_map(randomNum, full_map, all_treasures);

	generate_map(4, full_map, all_treasures);

    // initializing stats
    int score = 0, moves = 25;
    int hints = 3;
    int x_coord_entered = 0, y_coord_entered = 0;
	int lives = 3, radarAttempts = 2;
	int valid = 0, quit = 0;
	char choice = ' ';
	int newDisplay = 1;

    // display instructions

	display_welcome();

    /* GAME LOOP */

	while(!is_game_over(all_treasures, moves, lives) && !quit){

		if(newDisplay){

			// display board

			display_map(player_map);

			// display status

			display_stats(score, moves, hints, lives, radarAttempts);

		}
		

		// display menu

		display_menu();

		// get player choice

		scanf(" %c", &choice);

		printf("\n");

		/*Menu Choice Options*/
		// R = Radar
		// I = Investigate
		// H = Hint

		switch (choice)
		{
		case 'R':
		case 'r':
			
			// using the last coords entered for current spot

			activate_radar(x_coord_entered, y_coord_entered, player_map, all_treasures, &radarAttempts);

			printf("\n");

			newDisplay = 0;

			break;

		case 'I': // investigate
		case 'i':

				// get player input

			do{

				printf("Enter a location (row(0-9) and col(0-9)) or -1 -1 to Quit\n");

				scanf("%d %d", &x_coord_entered, &y_coord_entered);

				// validate input

				if (x_coord_entered == -1 && y_coord_entered == -1){

					quit = 1;
					valid = 1;

				}
				else {

					//investigate location

					discover_coordinate(x_coord_entered, y_coord_entered, full_map, player_map, all_treasures, &valid, &score, &moves, &lives);

				}

			}while (!valid);

			newDisplay = 1;
			
			break;
		
		case 'H': //Hint
		case 'h':
		
			activate_hint(x_coord_entered, y_coord_entered, player_map, all_treasures, &hints);
			
			printf("\n");

			newDisplay = 0;

			break;

		case 'Q': // Quit
		case 'q':

			quit = 1;

			newDisplay = 0;
			
			break;

		default:

			printf("Invalid Command\n");

			newDisplay = 0;
			
			break;

		}

	}

	printf("\n");

	display_map(player_map);

	display_game_over(full_map, all_treasures, score, moves, hints, lives, quit);

    return 0;
}

void display_welcome (){

    printf("======================================================\n");
    printf(" Welcome to Treasure Hunt - The Lost Island\n");
    printf("======================================================\n");
    printf("Your mission is to find\n");
    printf("Golden Idol (2 cells) - 100 points\n");
    printf("Silver Chest (3 cells) - 150 points\n");
    printf("Ancient Artifact (4 cells) - 200 points\n");
    printf("Diamond Vault (4 cells) - 200 points\n");
    printf("xxx xxx Beware of Traps xxx xxx\n");

}

void display_stats (int score, int moves_remaining, int hints_remaining, int lives, int radarAttempts){

    printf("Score: %d\n", score);
    printf("Moves Remaining: %d\n", moves_remaining);
	printf("Lives Remaining: %d\n", lives);
	printf("Radar Uses Remaining: %d\n", radarAttempts);
    printf("Hint Uses Remaining: %d\n", hints_remaining);

}

void display_menu (){

	printf("Enter command:\n");
	/*Menu Choice Options*/
	// R = Radar
	// I = Investigate
	// H = Hint
	printf("R = Radar\n");
	printf("I = Investigate\n");
	printf("H = Hint\n");
	printf("Q = Quit\n");

	printf("\n");

}

/*general function arg order*/
/*coords (x, y), full map, discovered map, treasure arrays, modified values, const values*/

void display_map (char map[10][10]){

/*

		0   1   2   3   4   5   6   7   8   9
		|---------------------------------------|
	0   | %c | %c | %c | %c | %c | %c | %c | %c | %c | %c |
		|---------------------------------------|
	1   | %c | %c | %c | %c | %c | %c | %c | %c | %c | %c |
		|---------------------------------------|
	2   | %c | %c | %c | %c | %c | %c | %c | %c | %c | %c |
		|---------------------------------------|
	3   | %c | %c | %c | %c | %c | %c | %c | %c | %c | %c |
		|---------------------------------------|
	4   | %c | %c | %c | %c | %c | %c | %c | %c | %c | %c |
		|---------------------------------------|
	5   | %c | %c | %c | %c | %c | %c | %c | %c | %c | %c |
		|---------------------------------------|
	6   | %c | %c | %c | %c | %c | %c | %c | %c | %c | %c |
		|---------------------------------------|
	7   | %c | %c | %c | %c | %c | %c | %c | %c | %c | %c |
		|---------------------------------------|
	8   | %c | %c | %c | %c | %c | %c | %c | %c | %c | %c |
		|---------------------------------------|
	9   | %c | %c | %c | %c | %c | %c | %c | %c | %c | %c |
		|---------------------------------------|

*/

	printf("	  0   1   2   3   4   5   6   7   8   9\n");
	printf("	|---------------------------------------|\n");

	for (int i = 0; i < 10; i ++){

		printf("    %d   ", i);

		for (int j = 0; j < 10; j ++){

			printf("| %c ", map[i][j]);

		}

		printf("|\n");

		printf("	|---------------------------------------|\n");

	}

}

/*general function arg order*/
/*coords (x, y), full map, discovered map, treasure arrays, modified values, const values*/

void display_game_over (char full_map[10][10], Treasure all_treasures[7], int score, int moves, int hints, int lives, int quit){

	int trapsDiscovered = 0, treasuresFound = 0;

	for (int i = 0; i < 4; i ++){

		if(all_treasures[i].complete == 1){

			treasuresFound ++;

		}

	}

	printf("\n");

	if (treasuresFound == 4){

		printf("--- Congrats! You found all 4 treasures ---\n");


	}
	else if(moves <= 0){

		printf("--- You used up all 25 moves ---\n");

	}
	else if (lives <= 0){

		printf("--- You used up all 3 lives ---\n");

	}
	else if (quit == 1){

		printf("--- You quit the game ---\n");

	}

	printf("\n");

	//banner

	printf("======================================\n");
	
	printf("   GAME RESULTS\n");

	printf("======================================\n");

	//stats

	for (int i = 0; i < 4; i ++){

		printf("%s\n", all_treasures[i].name);

		printf("  Cells discovered: %d/%d\n", all_treasures[i].discoveredCells, all_treasures[i].size);

		if (all_treasures[i].complete){

			printf("  Status: COMPLETED ***\n");

		}
		else {

			printf("  Status: INCOMPLETE\n");

		}

	}

	printf("---------------------------------------\n");

	for (int i = 4; i < 7; i ++){

		if(all_treasures[i].complete == 1){

			trapsDiscovered ++;

		}

	}

	printf("Final Score:\t%d\n", score);

	printf("Moves Used:\t%d\n", 25 - moves);	

	printf("Treasures Found:  %d\n", treasuresFound);

	printf("Traps Discovered:  %d\n", trapsDiscovered);

	//reveal map

	printf("======================================\n");

	printf("   Hidden Treasure Map\n");

	printf("======================================\n");

	display_map(full_map);

}
int is_game_over(Treasure all_treasures[7], int moves, int lives){

	int notComplete = 0;

	for (int i = 0; i < 4; i++){ //check up until the traps

		if(all_treasures[i].complete != 1){

			notComplete++;

		}

	}

	if(notComplete == 0 || moves == 0 || lives == 0){ //if all treasures were complete (except for traps), out of moves, or out of lives

		return 1; // game over

	}
	else{

		return 0; // game not over

	}

}

void generate_map (int num, char map[10][10], Treasure all_treasures[7]){

	// for all maps

	//making entire map empty first
		generate_empty_map(map);

		for (int i = 0; i < 7; i ++){

			all_treasures[i].discoveredCells = 0;
			all_treasures[i].complete = 0;

		}


/*
	Map 1 (given)

		0   1   2   3   4   5   6   7   8   9
		|---------------------------------------|
	0 | . | . | . | . | . | . | . | . | . | . |
		|---------------------------------------|
	1 | . | . | G | G | . | . | T | . | . | . |
		|---------------------------------------|
	2 | . | . | . | . | . | . | . | A | . | . |
		|---------------------------------------|
	3 | . | T | . | . | . | . | . | A | . | . |
		|---------------------------------------|
	4 | . | . | S | . | . | . | . | A | . | . |
		|---------------------------------------|
	5 | . | . | S | . | T | . | . | A | . | . |
		|---------------------------------------|
	6 | . | . | S | . | . | . | . | . | . | . |
		|---------------------------------------|
	7 | . | . | . | . | . | . | . | . | . | . |
		|---------------------------------------|
	8 | . | . | . | D | D | D | D | . | . | . |
		|---------------------------------------|
	9 | . | . | . | . | . | . | . | . | . | . |
		|---------------------------------------|

		- Golden Idol (G) are at cell (1,2) and (1,3)
        - Silver Chest (S) are at cell (4,2), (5,2), (6,2)
        - Ancient Artifact (A) are at cell (2,7), (3,7), (4,7), (5,7)
        - Diamond Vault (D) are at cell (8,3), (8,4), (8,5), (8,6)
        - Trap (T) is at cell (1,6)
        - Trap (T) is at cell (3,1)
        - Trap (T) is at cell (5,4)
*/

	if(num == 1){ //map 1 (required to be exactly as given)
		
		/*
		[0,1,2,3,4,5,6]
		[G,S,A,D,T,T,T]
		*/

		strcpy(all_treasures[0].name, "Golden Idol");
		all_treasures[0].row[0] = 1; //G
		all_treasures[0].col[0] = 2;
		all_treasures[0].row[1] = 1;
		all_treasures[0].col[1] = 3;
		all_treasures[0].symbol = 'G';
		all_treasures[0].value = 100;
		all_treasures[0].size = 2;

		strcpy(all_treasures[1].name, "Silver Chest");
		all_treasures[1].row[0] = 4; //S
		all_treasures[1].col[0] = 2;
		all_treasures[1].row[1] = 5;
		all_treasures[1].col[1] = 2;
		all_treasures[1].row[2] = 6;
		all_treasures[1].col[2] = 2;
		all_treasures[1].symbol = 'S';
		all_treasures[1].value = 150;
		all_treasures[1].size = 3;

		strcpy(all_treasures[2].name, "Ancient Artifact");
		all_treasures[2].row[0] = 2; //A
		all_treasures[2].col[0] = 7;
		all_treasures[2].row[1] = 3;
		all_treasures[2].col[1] = 7;
		all_treasures[2].row[2] = 4;
		all_treasures[2].col[2] = 7;
		all_treasures[2].row[3] = 5;
		all_treasures[2].col[3] = 7;
		all_treasures[2].symbol = 'A';
		all_treasures[2].value = 200;
		all_treasures[2].size = 4;

		strcpy(all_treasures[3].name, "Diamond Vault");
		all_treasures[3].row[0] = 8; //D
		all_treasures[3].col[0] = 3;
		all_treasures[3].row[1] = 8;
		all_treasures[3].col[1] = 4;
		all_treasures[3].row[2] = 8;
		all_treasures[3].col[2] = 5;
		all_treasures[3].row[3] = 8;
		all_treasures[3].col[3] = 6;
		all_treasures[3].symbol = 'D';
		all_treasures[3].value = 200;
		all_treasures[3].size = 4;

		strcpy(all_treasures[4].name, "Trap");
		all_treasures[4].row[0] = 1; //T
		all_treasures[4].col[0] = 6;
		all_treasures[4].symbol = 'T';
		all_treasures[4].value = -50;
		all_treasures[4].size = 1;

		strcpy(all_treasures[5].name, "Trap");
		all_treasures[5].row[0] = 3; //T
		all_treasures[5].col[0] = 1;
		all_treasures[5].symbol = 'T';
		all_treasures[5].value = -50;
		all_treasures[5].size = 1;

		strcpy(all_treasures[6].name, "Trap");
		all_treasures[6].row[0] = 5; //T
		all_treasures[6].col[0] = 4;
		all_treasures[6].symbol = 'T';
		all_treasures[6].value = -50;
		all_treasures[6].size = 1;

	}
	else if (num == 2){ //map 2

		strcpy(all_treasures[0].name, "Golden Idol");
		all_treasures[0].row[0] = 6; //G
		all_treasures[0].col[0] = 1;
		all_treasures[0].row[1] = 7;
		all_treasures[0].col[1] = 1;
		all_treasures[0].symbol = 'G';
		all_treasures[0].value = 100;
		all_treasures[0].size = 2;

		strcpy(all_treasures[1].name, "Silver Chest");
		all_treasures[1].row[0] = 3; //S
		all_treasures[1].col[0] = 2;
		all_treasures[1].row[1] = 3;
		all_treasures[1].col[1] = 3;
		all_treasures[1].row[2] = 3;
		all_treasures[1].col[2] = 4;
		all_treasures[1].symbol = 'S';
		all_treasures[1].value = 150;
		all_treasures[1].size = 3;

		strcpy(all_treasures[2].name, "Ancient Artifact");
		all_treasures[2].row[0] = 8; //A
		all_treasures[2].col[0] = 6;
		all_treasures[2].row[1] = 8;
		all_treasures[2].col[1] = 7;
		all_treasures[2].row[2] = 8;
		all_treasures[2].col[2] = 8;
		all_treasures[2].row[3] = 8;
		all_treasures[2].col[3] = 9;
		all_treasures[2].symbol = 'A';
		all_treasures[2].value = 200;
		all_treasures[2].size = 4;

		strcpy(all_treasures[3].name, "Diamond Vault");
		all_treasures[3].row[0] = 6; //D
		all_treasures[3].col[0] = 5;
		all_treasures[3].row[1] = 7;
		all_treasures[3].col[1] = 5;
		all_treasures[3].row[2] = 8;
		all_treasures[3].col[2] = 5;
		all_treasures[3].row[3] = 9;
		all_treasures[3].col[3] = 5;
		all_treasures[3].symbol = 'D';
		all_treasures[3].value = 200;
		all_treasures[3].size = 4;

		strcpy(all_treasures[4].name, "Trap");
		all_treasures[4].row[0] = 3; //T
		all_treasures[4].col[0] = 1;
		all_treasures[4].symbol = 'T';
		all_treasures[4].value = -50;
		all_treasures[4].size = 1;

		strcpy(all_treasures[5].name, "Trap");
		all_treasures[5].row[0] = 1; //T
		all_treasures[5].col[0] = 7;
		all_treasures[5].symbol = 'T';
		all_treasures[5].value = -50;
		all_treasures[5].size = 1;

		strcpy(all_treasures[6].name, "Trap");
		all_treasures[6].row[0] = 5; //T
		all_treasures[6].col[0] = 5;
		all_treasures[6].symbol = 'T';
		all_treasures[6].value = -50;
		all_treasures[6].size = 1;

	}
	else if (num == 3){ //map 3

		strcpy(all_treasures[0].name, "Golden Idol");
		all_treasures[0].row[0] = 0; //G
		all_treasures[0].col[0] = 9;
		all_treasures[0].row[1] = 1;
		all_treasures[0].col[1] = 9;
		all_treasures[0].symbol = 'G';
		all_treasures[0].value = 100;
		all_treasures[0].size = 2;

		strcpy(all_treasures[1].name, "Silver Chest");
		all_treasures[1].row[0] = 5; //S
		all_treasures[1].col[0] = 1;
		all_treasures[1].row[1] = 6;
		all_treasures[1].col[1] = 1;
		all_treasures[1].row[2] = 7;
		all_treasures[1].col[2] = 1;
		all_treasures[1].symbol = 'S';
		all_treasures[1].value = 150;
		all_treasures[1].size = 3;

		strcpy(all_treasures[2].name, "Ancient Artifact");
		all_treasures[2].row[0] = 6; //A
		all_treasures[2].col[0] = 5;
		all_treasures[2].row[1] = 7;
		all_treasures[2].col[1] = 5;
		all_treasures[2].row[2] = 8;
		all_treasures[2].col[2] = 5;
		all_treasures[2].row[3] = 9;
		all_treasures[2].col[3] = 5;
		all_treasures[2].symbol = 'A';
		all_treasures[2].value = 200;
		all_treasures[2].size = 4;

		strcpy(all_treasures[3].name, "Diamond Vault");
		all_treasures[3].row[0] = 2; //D
		all_treasures[3].col[0] = 3;
		all_treasures[3].row[1] = 2;
		all_treasures[3].col[1] = 4;
		all_treasures[3].row[2] = 2;
		all_treasures[3].col[2] = 5;
		all_treasures[3].row[3] = 2;
		all_treasures[3].col[3] = 6;
		all_treasures[3].symbol = 'D';
		all_treasures[3].value = 200;
		all_treasures[3].size = 4;

		strcpy(all_treasures[4].name, "Trap");
		all_treasures[4].row[0] = 8; //T
		all_treasures[4].col[0] = 4;
		all_treasures[4].symbol = 'T';
		all_treasures[4].value = -50;
		all_treasures[4].size = 1;

		strcpy(all_treasures[5].name, "Trap");
		all_treasures[5].row[0] = 2; //T
		all_treasures[5].col[0] = 1;
		all_treasures[5].symbol = 'T';
		all_treasures[5].value = -50;
		all_treasures[5].size = 1;

		strcpy(all_treasures[6].name, "Trap");
		all_treasures[6].row[0] = 3; //T
		all_treasures[6].col[0] = 8;
		all_treasures[6].symbol = 'T';
		all_treasures[6].value = -50;
		all_treasures[6].size = 1;

	}

	else { //randomly generate map

	// fill in all treasures but w/o coords

	strcpy(all_treasures[0].name, "Golden Idol");
		all_treasures[0].symbol = 'G';
		all_treasures[0].value = 100;
		all_treasures[0].size = 2;

		strcpy(all_treasures[1].name, "Silver Chest");
		all_treasures[1].symbol = 'S';
		all_treasures[1].value = 150;
		all_treasures[1].size = 3;

		strcpy(all_treasures[2].name, "Ancient Artifact");
		all_treasures[2].symbol = 'A';
		all_treasures[2].value = 200;
		all_treasures[2].size = 4;

		strcpy(all_treasures[3].name, "Diamond Vault");
		all_treasures[3].symbol = 'D';
		all_treasures[3].value = 200;
		all_treasures[3].size = 4;

		strcpy(all_treasures[4].name, "Trap");
		all_treasures[4].symbol = 'T';
		all_treasures[4].value = -50;
		all_treasures[4].size = 1;

		strcpy(all_treasures[5].name, "Trap");
		all_treasures[5].symbol = 'T';
		all_treasures[5].value = -50;
		all_treasures[5].size = 1;

		strcpy(all_treasures[6].name, "Trap");
		all_treasures[6].symbol = 'T';
		all_treasures[6].value = -50;
		all_treasures[6].size = 1;


	int startX = 0;
	int startY = 0;
	int direction = 0; // 0 for - and 1 for |

	for (int i = 0; i < 7; i++){

		int isPlaced = 0;

		int nextX = 0, nextY = 0;

			while(!isPlaced){

				int canPlace = 1; // can be until proven otherwise

				startX = rand() % 10;
				startY = rand() % 10;
				direction = rand() % 2; // 0 for - and 1 for |

				for (int j = 0; j < all_treasures[i].size && canPlace == 1; j ++){ // dont need a break; if ur code is written right

					if (direction == 0){

						nextX = startX;
						nextY = startY + j;

					}
					else if (direction == 1){

						nextX = startX + j;
						nextY = startY;

					}

					if (nextX > 9 || nextY > 9 || map[nextX][nextY] != '.'){

						canPlace = 0;

					}

				}

				if (canPlace == 1){

					for (int j = 0; j < all_treasures[i].size; j ++){

						if (direction == 0){

							nextX = startX;
							nextY = startY + j;

						}
						else if (direction == 1){

							nextX = startX + j;
							nextY = startY;

						}

						all_treasures[i].row[j] = nextX; 
						all_treasures[i].col[j] = nextY;
						
						map[nextX][nextY] = all_treasures[i].symbol;
						
					}

					isPlaced = 1;

				}

			}

		}

	}
	// for all the maps

	//put treasure in map

		for(int i = 0; i < 7; i ++){ // 7 items

			for (int j = 0; j < all_treasures[i].size; j ++){ // however big the item is

				map[all_treasures[i].row[j]][all_treasures[i].col[j]] = all_treasures[i].symbol;

			}
		}

}

void generate_empty_map (char map[10][10]){

	for(int i = 0; i < 10; i ++){

			for (int j = 0; j < 10; j ++){

				map[i][j] = '.'; 

			}

		}
	
}

void activate_empty(int x, int y, char player_map[10][10], int* score, int* moves){

	printf("Nothing found!\n");

	player_map[x][y] = 'O';

	(*moves) --;

}

void discover_coordinate (int x, int y, char full_map[10][10], char player_map[10][10], Treasure all_treasures[7], int* valid, int* score, int* moves, int* lives){ 


	if ((x < 0 || x > 9) || (y < 0 || y > 9)){

		*valid = 0; // out of bounds

	}
	else if(player_map[x][y] == '.'){ //if the coordinate is undiscovered

		if(full_map[x][y] == 'T'){

			printf("\n");

			activate_trap(x,y,full_map,player_map,all_treasures,score,moves,lives);

		}
		else if (full_map[x][y] == '.'){

			printf("\n");

			activate_empty(x, y, player_map, score, moves);

		}
		else{

			printf("\n");

			activate_treasure(x,y,full_map,player_map,all_treasures,score,moves);

		}

		*valid = 1; //makes valid 0 or 1 to show if the coords were accepted

	}
	else {

		printf("This location is already entered\n");

		*valid = 0; //makes valid 0 or 1 to show if the coords were accepted

	}

}

/*general function arg order*/
/*coords (x, y), full map, discovered map, treasure arrays, modified values, const values*/

void activate_trap (int x, int y, char full_map[10][10], char player_map[10][10], Treasure all_treasures[], int* score, int* moves, int* lives){

	if (full_map[x][y] == 'T'){

		printf("@@@ TRAP HIT!!! @@@\n");
		printf("Value: -50\n");

		player_map[x][y] = 'T';

		int found = 0;
		for(int i = 4; i <= 6; i ++){ // traps are only in 4-6

			if (all_treasures[i].row[0] == x && all_treasures[i].col[0] == y){ 

				all_treasures[i].complete = 1;
				all_treasures[i].discoveredCells ++;


			}

		}

		(*score) -= 50;

		(*moves) --;

		(*lives) --;

	}

}
void activate_treasure (int x, int y, char full_map[10][10], char player_map[10][10], Treasure all_treasures[], int* score, int* moves){ 

	player_map[x][y] = full_map[x][y];

	printf("*** TREASURE HIT! ***\n");

	for (int i = 0; i < 4; i ++){

		if (all_treasures[i].symbol == full_map[x][y]){

			all_treasures[i].discoveredCells ++;

			if(all_treasures[i].discoveredCells != all_treasures[i].size){

				printf("You found part of %s!\n", all_treasures[i].name);
				printf("%s: %d/%d cells discovered.\n", all_treasures[i].name, all_treasures[i].discoveredCells, all_treasures[i].size);

			}
			else if(all_treasures[i].discoveredCells == all_treasures[i].size){

				printf("*** TREASURE COMPLETED! ***\n");
				printf("You found %s\n", all_treasures[i].name);
				printf("Value: %d points\n", all_treasures[i].value);

				all_treasures[i].complete = 1;

				(*score) += all_treasures[i].value;

			}

		}

	}

	printf("\n");

	(*moves) --;
	
}

/*general function arg order*/
/*coords (x, y), full map, discovered map, treasure arrays, modified values, const values*/

void findNearestTreasure(int playerX, int playerY, int* returnX, int* returnY, int* returnDistance, char player_map[10][10], Treasure all_treasures[7]){

	int manhattan = 0, minManhattan = 100;
	int closestIndex = -1, closestX = -1, closestY = -1;

	for(int i = 0; i < 4; i ++){ // just looping treasure

		for(int j = 0; j < all_treasures[i].size; j ++){

			if(player_map[all_treasures[i].row[j]][all_treasures[i].col[j]] == '.'){

				manhattan = abs(playerX - all_treasures[i].row[j]) + abs(playerY - all_treasures[i].col[j]);

				if (manhattan < minManhattan){

					minManhattan = manhattan;

					closestIndex = i;
					closestX = all_treasures[i].row[j];
					closestY = all_treasures[i].col[j];

				} 

			}

		}

	}

	*returnX = closestX;
	*returnY = closestY;
	*returnDistance = minManhattan;

}

void activate_radar(int playerX, int playerY, char player_map[10][10], Treasure all_treasures[7], int* radarAttempts){

	int returnX, returnY, distance;

	printf("================================\n");
	printf("   TREASURE RADAR\n");
	printf("================================\n");

	if((*radarAttempts) < 1){

		printf("\nNo radar attempts remaining.\n");

	}
	else{

		printf("\nYour current location: (%d,%d)\n", playerX, playerY);

		printf("\nNearest undiscovered treasure:\n");

		findNearestTreasure(playerX, playerY, &returnX, &returnY, &distance, player_map, all_treasures);

		printf("Distance: %d cells\n", distance);

		(*radarAttempts) --;

		printf("\nRadar uses remaining: %d\n", *radarAttempts);

	}

	printf("================================\n");

}

void activate_hint (int playerX, int playerY, char player_map[10][10], Treasure all_treasures[7], int* hints_left){

	int distance, returnX, returnY;

	printf("================================\n");
	printf("HINTs\n");
	printf("================================\n");

	if ((*hints_left) > 0){

		findNearestTreasure(playerX, playerY, &returnX, &returnY, &distance, player_map, all_treasures);

		printf("Your current location: (%d,%d)\n", playerX, playerY);
		printf("The nearest treasure is\n");

		/*
		
		DIRECTION DETERMINATIONS

			N

		W		E
			
			S

		*/

		if(returnX < playerX && returnY == playerY) printf("to the NORTH\n");
		else if(returnX == playerX && returnY > playerY) printf("to the EAST\n");
		else if(returnX > playerX && returnY == playerY) printf("to the SOUTH\n");
		else if(returnX == playerX && returnY < playerY) printf("to the WEST\n");

		else if(returnX < playerX && returnY > playerY) printf("to the NORTH-EAST\n");
		else if(returnX < playerX && returnY < playerY) printf("to the NORTH-WEST\n");
		else if(returnX > playerX && returnY > playerY) printf("to the SOUTH-EAST\n");
		else if(returnX > playerX && returnY < playerY) printf("to the SOUTH-WEST\n");

		(*hints_left) --;

		printf("Hint uses remaining: %d\n", *hints_left);

	}
	else {

		printf("No hints remaining.\n");

	}

	printf("================================\n");

}