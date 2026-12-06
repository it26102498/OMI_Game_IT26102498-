#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

#define PLAYER_COUNT 4
#define HAND_SIZE 8
#define DECK_SIZE 32
#define TEAM_TARGET 10

enum Suit {
    CLUBS = 0, DIAMONDS = 1, HEARTS = 2, SPADES = 3
};

typedef struct  {
    int rank;
    int suit;
} Card;

typedef struct {
    Card cards[HAND_SIZE];
    int count;
}Player;

typedef struct {
    Card card;
    int player;
}PlayedCard;

Player players[PLAYER_COUNT];
Card shuffledDeck[DECK_SIZE];
int nextDeckCard = 0;

/* --DECK_CREATE--*/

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

/*--SHUFFLE_THE_DECK--*/

void shuffle_deck(Card deck[DECK_SIZE]) {
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
        }
}

/*--CARDS_TO_PLAYERS--*/

void add_card_to_player(int player,Card card) {
    if (players[player].count < HAND_SIZE) {
        players[player].cards[players[player].count] = card;
        players[player].count++;
    }
}

/*--DISTRIBUTE_THE_CARDS--*/

void deal_initial_four(int firstPlayer) {
    initialize_deck(shuffledDeck);
    shuffle_deck(shuffledDeck);
    for (int p = 0; p < PLAYER_COUNT; p++) {
        players[p].count = 0;
    }
    nextDeckCard = 0;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        int p = (firstPlayer + i) % PLAYER_COUNT;
        add_card_to_player(p, shuffledDeck[nextDeckCard++]);
    }
}

/*--DISTRICUTE_THE_REMAIN_CARDS--*/

void distribute_remaining_cards(int firstPlayer) {
    while (nextDeckCard < DECK_SIZE) {
        for (int i = 0; i < PLAYER_COUNT && nextDeckCard < DECK_SIZE; i++) {
            int p = (firstPlayer + i) % PLAYER_COUNT;
            add_card_to_player(p, shuffledDeck[nextDeckCard++]);
        }
    }
}

/*--DISPLAY_THE_1ST_CARD--*/

void display_human_hand(void) {
    printf("\n----YOUR HAND (PLAYER 1)----\n");
    for (int i = 0; i < players[0].count; i++) {
        printf("%d. ", i + 1);
        print_card(players[0].cards[i]);
        printf("\n");
    }
    printf("---------------------\n");
}

/*--SELECT_THE_TRUMP--*/

int select_trump(int selector, int dealNumber) {
    int trump;
    printf("\nPlayer %d selects the trump suit.\n", selector + 1);
    if (selector == 0) {
        int choice;
        do {
            printf("\nChoose trump:\n");
            printf("1.Clubs\n");
            printf("2.Diamonds\n");
            printf("3.Hearts\n");
            printf("4.Spades\n");
            printf("Enter your choice: ");

            if (scanf("%d", &choice) != 1) {
                while (getchar() != '\n') { }
                choice = 0; 
            }
        } while (choice < 1 || choice > 4);
        trump = choice - 1;
    } else { 
        trump = choose_ai_trump(selector);
    }
    char message[160];
    snprintf(message, sizeof(message),
            "Deal %d: Player %d  selectes %s as trump",
            dealNumber, selector + 1, get_suit_name(trump));
    log_message(message);
    
    return trump;
}

/*--COMPUTER_TRUMP_SELECT--*/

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

/*--DEALING_CARDS_TO_PLAYERS--*/

void add_card_to_player(Player *player, Card card) {
    player->cards[player->count] = card;
    player->count++;
}

/*--DISTRIBUTE_THE_CARDS--*/

void deal_cards(Card deck[DECK_SIZE], Player players[PLAYER_COUNT]) {
    int deck_index = 0;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        players[i].count = 0;
    }
    for (int card = 0; card < HAND_SIZE; card++) {
        for (int player = 0; player < PLAYER_COUNT; player++) {
            add_card_to_player(&players[player], deck[deck_index]);
        }
    }
}

/*--DISPLAY_PLAYER_CARD--*/

const char *get_rank_name(int rank) {
    switch (rank) {
        case 11: return "Jack";
        case 12: return "Queen";
        case 13: return "King";
        case 14: return "Ace";
        default : return rank >= 7 && rank <= 10
        ? (rank == 10 ? "10": rank == 9 ? "9": rank == 8 ? "8": "7")
        : "Unknown";
    }
}

const char *get_suit_name(int suit) {
    switch (suit) {
    case CLUBS: return "Clubs";
    case DIAMONDS: return "Diamonds";
    case HEARTS: return "Hearts";
    case SPADES: return "Spades";    
    default: return "Unknoiwn";
    }
}

void display_hand(Player *player) {
    for (int i = 0; i < player->count; i++) {
        printf("%d. %s of %s\n",
            i + 1,
            get_rank_name(player->cards[i].rank),
            get_suit_name(player->cards[i].suit));
    }
}

/*--CHECH_IF_PLAYER_HAS_A_SUIT--*/

int has_suit(Player *player, int suit) {
    for (int i = 0; i < player->count; i++) {
        if (player->cards[i].suit == suit) {
            return 1;
        }
    }
    return 0;
}

/*--VALIDATE_PLAYER_CARD--*/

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

/*--REMOVE_PLAYED_CARD--*/

void remove_card(Player *player, int cardIndex) {
    for (int i = cardIndex; i < player->count - 1; i++) {
        player->cards[i] = player->cards[i + 1];
    }
    player->count--;
}

/*--AI_CARD_SELECTIOM--*/

int shoose_ai_card(Player *player, int leadSuit) {
    for (int i = 0; i < player->count; i++) {
        if (is_valid_play(player, i, leadSuit)) {
            return i;
        }
    }
    return -1;
}

/*--HUMAN_CARD_SELECTION--*/

int choose_human_card(Player *player, int leadSuit) {
    int choice;
    while (1) {
        display_hand(player);
        printf("\nChoose a card (1-%d): ", player->count);
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n') {
            }
            printf("Invalid input. Enter a number.\n");
            continue;
        }
        choice--;
        if (is_valid_play(player, choice, leadSuit)) {
            return choice;
        }
        printf("Invalid move ! Follow the lead suit if possible.\n");
    }
}

/*--CHECH_TRICK_WINNER--*/

int find_trick_winner(PlayedCard trick[PLAYER_COUNT], int leadSuit, int trumpSuit) {
    int winner = 0;
    for (int i = 1; i < PLAYER_COUNT; i++) {
        Card current = trick[i].card;
        Card best = trick[winner].card;
        if (current.suit == trumpSuit) {
            if (best.suit != trumpSuit || current.rank > best.rank) {
                winner = i;
            }
        }
        else if (best.suit != trumpSuit && current.suit == leadSuit) {
            if (best.suit != leadSuit || current.rank > best.rank) {
                winner = i;
            }
        }
        
    }
    return trick[winner].player;
}

/*--PLAY_ONE_TRICK--*/

int play_trick(int leader, int trumpSuit, int trickNumber, int leadSuit) {
    PlayedCard trick[PLAYER_COUNT];
    printf("\n----TRICK %d ----\n", trickNumber);
    for (int i = 0; i < PLAYER_COUNT; i++) {
        int currentPlayer =(leader + i) % PLAYER_COUNT;
        int cardIndex;
        printf("\nPlayer %d's turn.\n", currentPlayer + 1);
        if (currentPlayer == 0) {
            cardIndex = choose_human_card(&players[currentPlayer], leadSuit);
        }
        else {
            cardIndex = choose_ai_card(&players[currentPlayer], leadSuit);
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
        printf("Player %d played: ", currentPlayer +1);
        printf("%s of %s\n",get_rank_name(selectedCard.rank), get_suit_name(selectedCard.suit));
        remove_card(&players[currentPlayer], cardIndex);
    }
    int winner = find_trick_winner(trick, leadSuit, trumpSuit);
    printf("\nPlayer %d wins Trick %d!\n", winner + 1, trickNumber);
    return winner;
}

/*--TEAM_SCORING--*/

void display_team_score(int team1, int team2) {
    printf("\n----Team scores----\n");
    printf("Team1: %d tricks\n", team1);
    printf("Team2: %d tricks\n", team2);
    printf("----\n");
}

/*--GAME_LOGGING--*/

void log_message(const char *message) {
    FILE *file = fopen("omi_log.txt", "a");
    if (file == NULL) {
        printf("Error opening log file!\n");
        return ;
    }
    fprintf(file, "%s\n", message);
    fclose(file);
}

/*--MAIN_GAME_FUNCTION--*/

int main(void) {
    srand(time(NULL));
    int firstPlayer = 0;
    int team1Score = 0;
    int team2Score = 0;
    printf("====SRI LANKAN OMI GAME====");
    printf("\nStarting a new deal...\n");
    deal_initial_four(firstPlayer);
    int trumpSuit = select_trump(firstPlayer, 1);
    printf("\nTrump suit: %s\n", get_suit_name(trumpSuit));
    distribute_remaining_cards(firstPlayer);
    printf("\nAll cards have been distributed!\n");
    display_hand(&players[0]);
    int leader = firstPlayer;
    for (int trick = 1; trick <= HAND_SIZE; trick++) {
        int winner = play_trick(leader, trumpSuit, trick);
        if (winner == -1) {
            printf("Error playing trick!\n");
            return 1;
        }
        if (winner == 0 || winner == 2) {
            team1Score++;
        }
        else {
            team2Score++;
        }
        leader = winner;
        display_team_score(team1Score, team2Score);
    }
    printf("\n----DEAL FINISHED----\n");
    if (team1Score > team2Score) {
        printf("TEAM2 WINS THE DEAL!\n");
    }
    else if (team2Score > team1Score) {
        printf("TEAM2 WINS THE DEAL!\n");
    }
    else {
        printf("THE DEAL IS DRAW!\n");
    }
    printf("\nThanks for playing OMI!\n");
    return 0;
}
