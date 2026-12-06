#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PLAYER_COUNT 4
#define HAND_SIZE 8
#define DECK_SIZE 32

enum Suit {
    CLUBS = 0, DIAMONDS = 1, HEARTS = 2, SPADES = 3
};

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card cards[HAND_SIZE];
    int count;
} Player;

typedef struct {
    Card card;
    int player;
} PlayedCard;

Player players[PLAYER_COUNT];
Card shuffledDeck[DECK_SIZE];
int nextDeckCard = 0;

/* Function declarations */
void initialize_deck(Card deck[DECK_SIZE]);
void shuffle_deck(Card deck[DECK_SIZE]);
void add_card_to_player(int player, Card card);
void deal_initial_four(int firstPlayer);
void distribute_remaining_cards(int firstPlayer);
void display_hand(Player *player);
const char *get_rank_name(int rank);
const char *get_suit_name(int suit);
int choose_ai_trump(int player);
int select_trump(int selector, int dealNumber);
void log_message(const char *message);
int has_suit(Player *player, int suit);
int is_valid_play(Player *player, int cardIndex, int leadSuit);
void remove_card(Player *player, int cardIndex);
int choose_ai_card(Player *player, int playerIndex, int leadSuit,
                   int trumpSuit, PlayedCard trick[], int cardsPlayed);
int find_current_trick_winner(PlayedCard trick[], int cardsPlayed,
                              int leadSuit, int trumpSuit);
int choose_human_card(Player *player, int leadSuit);
int find_trick_winner(PlayedCard trick[PLAYER_COUNT], int leadSuit, int trumpSuit);
int play_trick(int leader, int trumpSuit, int trickNumber);
void display_team_score(int team1, int team2);

/* Create the 32-card deck */
void initialize_deck(Card deck[DECK_SIZE]) {
    int index = 0;

    for (int suit = 0; suit < 4; suit++) {
        for (int rank = 7; rank <= 14; rank++) {
            deck[index].rank = rank;
            deck[index].suit = suit;
            index++;
        }
    }
}

/* Shuffle the deck */
void shuffle_deck(Card deck[DECK_SIZE]) {
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

/* Add a card to a player's hand */
void add_card_to_player(int player, Card card) {
    if (player >= 0 && player < PLAYER_COUNT &&
        players[player].count < HAND_SIZE) {
        players[player].cards[players[player].count] = card;
        players[player].count++;
    }
}

/* Give the first four cards to each player */
void deal_initial_four(int firstPlayer) {
    initialize_deck(shuffledDeck);
    shuffle_deck(shuffledDeck);

    for (int p = 0; p < PLAYER_COUNT; p++) {
        players[p].count = 0;
    }

    nextDeckCard = 0;

    for (int card = 0; card < 4; card++) {
        for (int i = 0; i < PLAYER_COUNT; i++) {
            int player = (firstPlayer + i) % PLAYER_COUNT;
            add_card_to_player(player, shuffledDeck[nextDeckCard]);
            nextDeckCard++;
        }
    }
}

/* Give the remaining four cards to each player */
void distribute_remaining_cards(int firstPlayer) {
    while (nextDeckCard < DECK_SIZE) {
        for (int i = 0; i < PLAYER_COUNT && nextDeckCard < DECK_SIZE; i++) {
            int player = (firstPlayer + i) % PLAYER_COUNT;
            add_card_to_player(player, shuffledDeck[nextDeckCard]);
            nextDeckCard++;
        }
    }
}

/* Card names */
const char *get_rank_name(int rank) {
    switch (rank) {
        case 11: return "Jack";
        case 12: return "Queen";
        case 13: return "King";
        case 14: return "Ace";
        default:
            if (rank >= 7 && rank <= 10) {
                static char number[3];
                snprintf(number, sizeof(number), "%d", rank);
                return number;
            }
            return "Unknown";
    }
}

const char *get_suit_name(int suit) {
    switch (suit) {
        case CLUBS: return "Clubs";
        case DIAMONDS: return "Diamonds";
        case HEARTS: return "Hearts";
        case SPADES: return "Spades";
        default: return "Unknown";
    }
}

/* Display a player's cards */
void display_hand(Player *player) {
    for (int i = 0; i < player->count; i++) {
        printf("%d. %s of %s\n",
               i + 1,
               get_rank_name(player->cards[i].rank),
               get_suit_name(player->cards[i].suit));
    }
}

/* Check whether a player has a particular suit */
int has_suit(Player *player, int suit) {
    for (int i = 0; i < player->count; i++) {
        if (player->cards[i].suit == suit) {
            return 1;
        }
    }
    return 0;
}

/* Choose trump for a computer player */
int choose_ai_trump(int player) {
    int suitCount[4] = {0, 0, 0, 0};

    for (int i = 0; i < players[player].count; i++) {
        suitCount[players[player].cards[i].suit]++;
    }

    int bestSuit = 0;
    for (int suit = 1; suit < 4; suit++) {
        if (suitCount[suit] > suitCount[bestSuit]) {
            bestSuit = suit;
        }
    }

    return bestSuit;
}

/* Select the trump suit */
int select_trump(int selector, int dealNumber) {
    int trump;

    printf("\nPlayer %d selects the trump suit.\n", selector + 1);

    if (selector == 0) {
        int choice;

        do {
            printf("\nChoose trump:\n");
            printf("1. Clubs\n");
            printf("2. Diamonds\n");
            printf("3. Hearts\n");
            printf("4. Spades\n");
            printf("Enter your choice: ");

            if (scanf("%d", &choice) != 1) {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }
                choice = 0;
            }
        } while (choice < 1 || choice > 4);

        trump = choice - 1;
    } else {
        trump = choose_ai_trump(selector);
        printf("Computer selected %s.\n", get_suit_name(trump));
    }

    char message[160];
    snprintf(message, sizeof(message),
             "Deal %d: Player %d selected %s as trump",
             dealNumber, selector + 1, get_suit_name(trump));
    log_message(message);

    return trump;
}

/* Check whether a card is a legal play */
int is_valid_play(Player *player, int cardIndex, int leadSuit) {
    if (cardIndex < 0 || cardIndex >= player->count) {
        return 0;
    }

    if (leadSuit == -1) {
        return 1;
    }

    if (player->cards[cardIndex].suit == leadSuit) {
        return 1;
    }

    if (has_suit(player, leadSuit)) {
        return 0;
    }

    return 1;
}

/* Remove a played card from a player's hand */
void remove_card(Player *player, int cardIndex) {
    for (int i = cardIndex; i < player->count - 1; i++) {
        player->cards[i] = player->cards[i + 1];
    }
    player->count--;
}

/* Find the winner among the cards played so far.
   Returns the actual player number, or -1 if no card has been played. */
int find_current_trick_winner(PlayedCard trick[], int cardsPlayed,
                              int leadSuit, int trumpSuit) {
    if (cardsPlayed <= 0) {
        return -1;
    }

    int winnerIndex = 0;

    for (int i = 1; i < cardsPlayed; i++) {
        Card current = trick[i].card;
        Card best = trick[winnerIndex].card;

        if (current.suit == trumpSuit) {
            if (best.suit != trumpSuit || current.rank > best.rank) {
                winnerIndex = i;
            }
        } else if (best.suit != trumpSuit && current.suit == leadSuit) {
            if (best.suit != leadSuit || current.rank > best.rank) {
                winnerIndex = i;
            }
        }
    }

    return trick[winnerIndex].player;
}

/* Rule-based AI: conserve cards when a teammate is winning;
   otherwise try to win with the lowest-ranked winning card. */
int choose_ai_card(Player *player, int playerIndex, int leadSuit,
                   int trumpSuit, PlayedCard trick[], int cardsPlayed) {
    int lowestCard = -1;
    int lowestRank = 100;

    /* Find the lowest legal card in the AI's hand. */
    for (int i = 0; i < player->count; i++) {
        if (is_valid_play(player, i, leadSuit) &&
            player->cards[i].rank < lowestRank) {
            lowestRank = player->cards[i].rank;
            lowestCard = i;
        }
    }

    if (lowestCard == -1) {
        return -1;
    }

    /* If the AI is leading, start with its lowest legal card. */
    if (cardsPlayed == 0) {
        return lowestCard;
    }

    int currentWinner = find_current_trick_winner(
        trick, cardsPlayed, leadSuit, trumpSuit
    );

    /* Players opposite each other are teammates: 0+2 and 1+3. */
    int teammate = (playerIndex + 2) % PLAYER_COUNT;

    if (currentWinner == teammate) {
        /* Try not to overtake the teammate's winning card. */
        for (int i = 0; i < player->count; i++) {
            if (!is_valid_play(player, i, leadSuit)) {
                continue;
            }

            PlayedCard testTrick[PLAYER_COUNT];

            for (int j = 0; j < cardsPlayed; j++) {
                testTrick[j] = trick[j];
            }

            testTrick[cardsPlayed].card = player->cards[i];
            testTrick[cardsPlayed].player = playerIndex;

            int newWinner = find_current_trick_winner(
                testTrick, cardsPlayed + 1, leadSuit, trumpSuit
            );

            if (newWinner == teammate) {
                return i;
            }
        }

        /* Every legal card would overtake the teammate; use the lowest. */
        return lowestCard;
    }

    /* An opponent is currently winning: find the cheapest card that wins. */
    int winningCard = -1;
    int lowestWinningRank = 100;

    for (int i = 0; i < player->count; i++) {
        if (!is_valid_play(player, i, leadSuit)) {
            continue;
        }

        PlayedCard testTrick[PLAYER_COUNT];

        for (int j = 0; j < cardsPlayed; j++) {
            testTrick[j] = trick[j];
        }

        testTrick[cardsPlayed].card = player->cards[i];
        testTrick[cardsPlayed].player = playerIndex;

        int newWinner = find_current_trick_winner(
            testTrick, cardsPlayed + 1, leadSuit, trumpSuit
        );

        if (newWinner == playerIndex &&
            player->cards[i].rank < lowestWinningRank) {
            lowestWinningRank = player->cards[i].rank;
            winningCard = i;
        }
    }

    if (winningCard != -1) {
        return winningCard;
    }

    /* No legal card can win, so discard the lowest legal card. */
    return lowestCard;
}

/* Human chooses a legal card */
int choose_human_card(Player *player, int leadSuit) {
    int choice;

    while (1) {
        display_hand(player);
        printf("\nChoose a card (1-%d): ", player->count);

        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            printf("Invalid input. Enter a number.\n");
            continue;
        }

        choice--;

        if (is_valid_play(player, choice, leadSuit)) {
            return choice;
        }

        printf("Invalid move! Follow the lead suit if possible.\n");
    }
}

/* Find the winner of a trick */
int find_trick_winner(PlayedCard trick[PLAYER_COUNT],
                      int leadSuit, int trumpSuit) {
    int winner = 0;

    for (int i = 1; i < PLAYER_COUNT; i++) {
        Card current = trick[i].card;
        Card best = trick[winner].card;

        if (current.suit == trumpSuit) {
            if (best.suit != trumpSuit || current.rank > best.rank) {
                winner = i;
            }
        } else if (best.suit != trumpSuit && current.suit == leadSuit) {
            if (best.suit != leadSuit || current.rank > best.rank) {
                winner = i;
            }
        }
    }

    return trick[winner].player;
}

/* Play one complete trick */
int play_trick(int leader, int trumpSuit, int trickNumber) {
    PlayedCard trick[PLAYER_COUNT];
    int leadSuit = -1;

    printf("\n---------- TRICK %d ----------\n", trickNumber);

    for (int i = 0; i < PLAYER_COUNT; i++) {
        int currentPlayer = (leader + i) % PLAYER_COUNT;
        int cardIndex;

        printf("\nPlayer %d's turn.\n", currentPlayer + 1);

        if (currentPlayer == 0) {
            cardIndex = choose_human_card(&players[currentPlayer], leadSuit);
        } else {
            cardIndex = choose_ai_card(
                &players[currentPlayer],
                currentPlayer,
                leadSuit,
                trumpSuit,
                trick,
                i
            );
        }

        if (cardIndex < 0) {
            printf("No valid card available!\n");
            return -1;
        }

        Card selectedCard = players[currentPlayer].cards[cardIndex];

        if (leadSuit == -1) {
            leadSuit = selectedCard.suit;
        }

        trick[i].card = selectedCard;
        trick[i].player = currentPlayer;

        printf("Player %d played: %s of %s\n",
               currentPlayer + 1,
               get_rank_name(selectedCard.rank),
               get_suit_name(selectedCard.suit));

        remove_card(&players[currentPlayer], cardIndex);
    }

    int winner = find_trick_winner(trick, leadSuit, trumpSuit);

    printf("\nPlayer %d wins Trick %d!\n", winner + 1, trickNumber);

    return winner;
}

/* Display the two team trick scores */
void display_team_score(int team1, int team2) {
    printf("\n-------- TEAM SCORES --------\n");
    printf("Team 1 (Player 1 + Player 3): %d tricks\n", team1);
    printf("Team 2 (Player 2 + Player 4): %d tricks\n", team2);
    printf("-----------------------------\n");
}

/* Save game messages to a log file */
void log_message(const char *message) {
    FILE *file = fopen("omi_log.txt", "a");

    if (file == NULL) {
        printf("Error opening log file!\n");
        return;
    }

    fprintf(file, "%s\n", message);
    fclose(file);
}

/* Main game */
int main(void) {
    srand((unsigned int)time(NULL));

    int firstPlayer = 0;
    int team1Score = 0;
    int team2Score = 0;

    printf("==== SRI LANKAN OMI GAME ====\n");
    printf("Starting a new deal...\n");

    /* Deal four cards to each player first */
    deal_initial_four(firstPlayer);

    /* Select trump after the first four cards */
    int trumpSuit = select_trump(firstPlayer, 1);

    printf("\nTrump suit: %s\n", get_suit_name(trumpSuit));

    /* Deal the remaining four cards to each player */
    distribute_remaining_cards(firstPlayer);

    printf("\nAll cards have been distributed!\n");
    printf("\nYour hand (Player 1):\n");
    display_hand(&players[0]);

    int leader = firstPlayer;

    /* Play all eight tricks and count each team's tricks */
    for (int trick = 1; trick <= HAND_SIZE; trick++) {
        int winner = play_trick(leader, trumpSuit, trick);

        if (winner == -1) {
            printf("Error playing trick!\n");
            return 1;
        }

        /* Team 1: Players 1 and 3 */
        if (winner == 0 || winner == 2) {
            team1Score++;
        }
        /* Team 2: Players 2 and 4 */
        else {
            team2Score++;
        }

        /* The trick winner leads the next trick */
        leader = winner;

        display_team_score(team1Score, team2Score);
    }

    printf("\n========== DEAL FINISHED ==========\n");

    if (team1Score > team2Score) {
        printf("TEAM 1 WINS THE DEAL!\n");
    } else if (team2Score > team1Score) {
        printf("TEAM 2 WINS THE DEAL!\n");
    } else {
        printf("THE DEAL IS DRAW!\n");
    }

    printf("\nThanks for playing OMI!\n");

    return 0;
}
