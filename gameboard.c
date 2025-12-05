#include "gameboard.h"

/**
 * Creates a game board and returns a pointer to it
 * @param width An integer describing width of the gameboard
 * @param height An integer describing height of the gameboard
 * 
 * @return Pointer to Gameboard
 */
Gameboard* create_gameboard(int width, int height) {
    // Initialize gamebaord and assign basic attributes
    Gameboard* gameboard = malloc(sizeof(Gameboard));

    gameboard->width = width;
    gameboard->height = height;
    gameboard->num_shots = 0;

    // Randomly determine number of ships and assign to gameboard
    gameboard->num_ships = rand_num(11);
    while (gameboard->num_ships < 5) {
        gameboard->num_ships = rand_num(11);
    }
    
    // Dynamically allocate space for the 2D arrays
    gameboard->game_state = malloc(width * sizeof(char*));
    for (int y = 0; y < width; y++) {
        gameboard->game_state[y] = malloc(height * sizeof(char));
    }

    gameboard->grid_positions = malloc(width * sizeof(char*));
    for (int y = 0; y < width; y++) {
        gameboard->grid_positions[y] = malloc(height * sizeof(char));
    }

    // Initialize 2D arrays with .'s
    for (int x = 0; x < width; x ++) {
        for (int y = 0; y < height; y ++) {
            gameboard->game_state[x][y] = '.';
            gameboard->grid_positions[x][y] = '.';
        }
    }

    // Randomly determine location of the ships, reroll if occupied
    for (int i = 0; i < (int)gameboard->num_ships; i++) {
        // Generate random coordinates
        int x = rand_num(width);
        int y = rand_num(height);

        // Check if occupied, reroll if not
        while (gameboard->grid_positions[x][y] == 'X') {
            // Generate more random coordinates
            x = rand_num(width);
            y = rand_num(height);
        }

        // Mark as occupied
        gameboard->grid_positions[x][y] = 'X';
    }

    return gameboard;
}

/**
 * Prints game state to stdout
 * @param gameboard A pointer to a gameboard
 * @return Nothing
 */
void print_game_state(Gameboard* gameboard) {
    printf(" ");
    for (int x = 0; x < (int)gameboard->width; x++) {
        printf(" %d", x + 1);
    }
    printf("\n");

    for (int y = 0; y < (int)gameboard->height; y ++) {
        printf("%c ", 'A' + y);

        for (int x = 0; x < (int)gameboard->width; x ++) {
            printf("%c ", gameboard->game_state[x][y]);
        }
        printf("\n");
    }
}    

/**
 * Checks if the given board position hits a ship on the gameboard, marks as hit if so
 * @param gameboard A pointer to a gameboard
 * @param board_position An object of type BoardPosition
 * @return one of the named macros: RESULT_HIT, RESULT_MISS, or RESULT_REPEAT
 */
int check_for_hit(Gameboard* gameboard, BoardPosition board_position) {
    int x = board_position.col;
    int y = board_position.row;
    
    if ((x < 0 || x >= (int)gameboard->width )|| (y < 0 || y >= (int)gameboard->height)) {
        errx(EXIT_FAILURE, "Error, board position not valid when recording hit");
    }

    char state = gameboard->game_state[x][y];
    char grid = gameboard->grid_positions[x][y];

    if (state != '.') { // if not new shot, return RESULT REPEAT
        return RESULT_REPEAT;
    } else {
        gameboard->num_shots += 1;
        if (grid == 'X') { // it hits
            return RESULT_HIT;
        } else if (grid == '.') { // or it misses
            return RESULT_MISS;
        }
    }

    errx(EXIT_FAILURE, "Error, check_for_hit received a gameboard that contains unexpected output. Each element should be 'o', '.', or 'X'");
    return EXIT_FAILURE;
}

/**
 * If the given board position is valid, changes game state to say a hit has occurred at the game position
 * @param gameboard A pointer to a gameboard
 * @param board_position An object of type BoardPosition
 * @return Nothing
 */
void record_hit(Gameboard* gameboard, BoardPosition board_position) {
    // Check if BoardPosition is valid
    int x = board_position.col;
    int y = board_position.row;

    if ((x < 0 || x >= (int)gameboard->width )|| (y < 0 || y >= (int)gameboard->height)) {
        errx(EXIT_FAILURE, "Error, board position not valid when recording hit");
    }

    // Record in the gamesate that a hit has occured at the given game boad position
    gameboard->game_state[x][y] = 'X';   
}

/**
 * If the board position is valid, records a miss in the game state
 * @param gameboard A pointer to a gameboard
 * @param board_position An object of type BoardPosition
 * @return Nothing
 */
void record_miss(Gameboard* gameboard, BoardPosition board_position) {
    // Check if BoardPosition is valid
    int x = board_position.col;
    int y = board_position.row;

    if ((x < 0 || x >= (int)gameboard->width )|| (y < 0 || y >= (int)gameboard->height)) {
        errx(EXIT_FAILURE, "Error, board position not valid when recording hit");
    }

    // Record in the gamesate that a hit has occured at the given game boad position
    gameboard->game_state[x][y] = 'o';   
}

/**
 * Checks a gameboard to see if all ships have been sunk
 * @param gameboard A pointer to a gameboard
 * @return non-zero if victory, zero otherwise
 */
int is_victory(Gameboard* gameboard) {
    // Check if all ships have been sunk by player by comparing game state to ship locations
    char state;
    char grid;
    
    for (int y = 0; y < (int)gameboard->height; y ++) {
        for (int x = 0; x < (int)gameboard->width; x ++) {
            state = gameboard->game_state[x][y];
            grid = gameboard->grid_positions[x][y];
            if (grid == 'X') {
                if (state != 'X') {
                    return 0; // return false if state and grid variables don't equal X
                }
            }
        }
    }
    // Return result
    return 1; // 
}

/**
 * Frees all the memory associated with a given gameboard
 * @param gameboard A pointer to a gameboard
 * @return Nothing
 */
void destroy_gameboard(Gameboard* gameboard) {
    // Free all memory associated with given Gameboard
    for (int y = 0; y < (int)gameboard->width; y++) {
        free(gameboard->game_state[y]);
    }
    
    free(gameboard->game_state);
    
    for (int y = 0; y < (int)gameboard->width; y++) {
        free(gameboard->grid_positions[y]);
    }
    free(gameboard->grid_positions);
    
    free(gameboard);
}
 