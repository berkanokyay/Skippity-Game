//Berkan Okyay 22011074 
//video linki: https://youtu.be/Ipg6deQujoQ?si=WNl4X6qpw63zmGVf
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 20
#define COLORS "ABCDE"
#define EMPTY ' '

// Oyun tahtasını temsil eden struct
typedef struct {
    int size;
    char **board;
} GameBoard;

// Oyuncu yapısı: oyuncunun adı, puanı ve topladığı taş setleri
typedef struct {
    char name[50];
    int score;
    int sets[5];  // A, B, C, D, E renklerinin sayısını tutacak dizi
} Player;

// Oyun tahtası ve oyuncu puanlarını saklamak için gereken struct
typedef struct {
    GameBoard *board;
    Player players[2];
} GameState;

// Stack yapısındaki düğüm
typedef struct MoveNode {
    GameState *state;
    struct MoveNode *next;
} MoveNode;

// Stack yapısı
typedef struct {
    MoveNode *top;
} Stack;

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

void my_sleep(int seconds) {
#ifdef _WIN32
    Sleep(seconds * 1000);
#else
    sleep(seconds);
#endif
}

// Kullanılan fonksiyon prototipleri
Stack* create_stack();
GameBoard* load_game(const char* filename, Player* players, int* current_player);
GameBoard* create_board(int size);
void print_board(GameBoard* gb);
void push(Stack* stack, GameBoard* gb, Player* players);
int make_move(GameBoard* gb, Player* current, int start_row, int start_col, int end_row, int end_col, int is_player);
int computer_move(GameBoard* gb, Player* player , Player* opponent);
void display_score(Player* player);
int has_valid_moves(GameBoard* gb);
void determine_winner(Player* players, int num_players);
GameState* take(Stack* stack);
void save_game(GameBoard* gb, Player* players, int current_player, const char* filename);
void my_sleep(int seconds);
void clear_stack(Stack* stack);


// Stack oluşturma fonksiyonu
Stack* create_stack() {
    Stack *stack = malloc(sizeof(Stack));
    stack->top = NULL;
    return stack;
}

// Stack'e tahtayı ve oyuncu bilgilerini ekleme fonksiyonu
void push(Stack *stack, GameBoard *board, Player players[2]) {
    MoveNode *node = malloc(sizeof(MoveNode));
    node->state = malloc(sizeof(GameState));
    node->state->board = malloc(sizeof(GameBoard));
    node->state->board->size = board->size;
    int i;

    node->state->board->board = malloc(board->size * sizeof(char*));
    for (i = 0; i < board->size; i++) {
        node->state->board->board[i] = malloc(board->size * sizeof(char));
        memcpy(node->state->board->board[i], board->board[i], board->size * sizeof(char));
    }

    // Oyuncuların durumunu kopyalıyoruz
    strcpy(node->state->players[0].name, players[0].name);
    node->state->players[0].score = players[0].score;
    memcpy(node->state->players[0].sets, players[0].sets, sizeof(players[0].sets));

    strcpy(node->state->players[1].name, players[1].name);
    node->state->players[1].score = players[1].score;
    memcpy(node->state->players[1].sets, players[1].sets, sizeof(players[1].sets));

    node->next = stack->top;
    stack->top = node;
}

// Stack'ten tahtayı ve oyuncu bilgilerini çıkaran fonksiyon
GameState* take(Stack *stack) {
    if (stack->top == NULL) {
        return NULL;
    }

    MoveNode *temp = stack->top;
    GameState *state = temp->state;
    stack->top = temp->next;
    free(temp);

    return state;
}

// Stack'i temizler
void clear_stack(Stack *stack) {
    int i;
    while (stack->top != NULL) {
        GameState *state = take(stack);

        for (i = 0; i < state->board->size; i++) {
            free(state->board->board[i]);
        }
        free(state->board->board);
        free(state->board);
        free(state);
    }
    free(stack);
}

// Oyun tahtasını oluşturan fonksiyon
GameBoard* create_board(int size) {
    int i,j;
    GameBoard *gb = malloc(sizeof(GameBoard));
    if (!gb) {
        printf("Bellek tahsis hatası!\n");
        exit(1);
    }
    gb->size = size;

    gb->board = malloc(size * sizeof(char*));
    if (!gb->board) {
        printf("Bellek tahsis edilemedi!\n");
        free(gb);

        exit(1);
    }
    for ( i = 0; i < size; i++) {
        gb->board[i] = malloc(size * sizeof(char));
        if (!gb->board[i]) {
            printf("Bellek tahsis edilemedi!\n");
            for (j = 0; j < i; j++) {
                free(gb->board[j]);
            }
            free(gb->board);
            free(gb);
            exit(1);
        }
    }

    //Oyun tahtası taşlarını rastgele oluşyurmak için rand fonksiyonun çağırdık
    srand(time(NULL));
    for ( i = 0; i < size; i++) {
        for ( j = 0; j < size; j++) {
            gb->board[i][j] = COLORS[rand() % 5];
        }
    }

    // Merkezi dört hücreyi boş bırakma
    if (size > 2) {
        int center = size / 2;

        gb->board[center - 1][center - 1] = EMPTY;
        gb->board[center - 1][center] = EMPTY;
        gb->board[center][center - 1] = EMPTY;
        gb->board[center][center] = EMPTY;
    }

    return gb;
}

// Oyun tahtasını ekrana bas
void print_board(GameBoard *gb) {
    if (!gb || !gb->board) {
        printf("Geçersiz oyun tahtası!\n");
        return;
    }
    printf("\nOyun Tahtasi:\n");
    int i,j;
    for (i = 0; i < gb->size; i++) {
        for (j = 0; j < gb->size; j++) {
            printf("| %c ", gb->board[i][j]);
        }
        printf("|\n");
    }
}

void collect_piece(Player *player, char piece) {
    int color_index = -1;
    int a = 1;
    int i = 0;
    while(COLORS[i]!= '\0' && a!= 0 ){
        if (COLORS[i] == piece) {
            color_index = i;
            a= 0;
            
        }
        else{
            i= i+1;
            
        }
    }
    

    if (color_index != -1) {
        player->sets[color_index]++;
        // Tam setlerin sayısını güncelleme
        int min_set = player->sets[0];
        for (int i = 1; i < 5; i++) {
            if (player->sets[i] < min_set) {
                min_set = player->sets[i];
            }
        }
        player->score = min_set; // Oyuncunun skoru, en düşük set sayısına eşitlenir
    }
}

// Taşların tahtadan kaldırılması ve hedefe yerleştirilmesi için gereken fonksiyon
int make_move(GameBoard *gb, Player *player, int start_row, int start_col, int end_row, int end_col, int print_errors) {
    // Hamle tahtanın sınırları içinde olmalı
    if (start_row < 0 || start_row >= gb->size || start_col < 0 || start_col >= gb->size ||
        end_row < 0 || end_row >= gb->size || end_col < 0 || end_col >= gb->size) {
        if (print_errors) {
            printf("Geçersiz koordinatlar! Lütfen tahtanın sınırları içinde kalın.\n");
        }
        return 0;
    }

    // Başlangıç ve bitiş noktalarının geçerliliğini kontrol etme
    char start = gb->board[start_row][start_col];
    char end = gb->board[end_row][end_col];

    // Başlangıç noktası boş veya hedef nokta dolu ise geçersiz hamle
    if (start == EMPTY || end != EMPTY) {
        if (print_errors) {
            printf("Geçersiz hamle! Başlangıç noktası boş veya hedef dolu.\n");
        }
        return 0;
    }

    // Hamle doğru yönde mi ve atlama var mı
    int row_diff = end_row - start_row;
    int col_diff = end_col - start_col;

    // Yatay veya dikey yönde birer hücre atlanmalı
    if ((abs(row_diff) == 2 && col_diff == 0) || (row_diff == 0 && abs(col_diff) == 2)) {
        int mid_row = start_row + row_diff / 2;
        int mid_col = start_col + col_diff / 2;

        // Atlama noktasında taş olmalı
        if (gb->board[mid_row][mid_col] != EMPTY) {
            // Oyuncunun taşı toplamasını sağla ve puanı güncelle
            collect_piece(player, gb->board[mid_row][mid_col]);

            // Taşı hedefe yerleştirme
            gb->board[end_row][end_col] = start;
            gb->board[mid_row][mid_col] = EMPTY;
            gb->board[start_row][start_col] = EMPTY;
            return 1;
        }
    }

    if (print_errors) {
        printf("Geçersiz hamle! Doğru yönde atlama yapılmadı veya ortada taş yok.\n");
    }
    return 0;
}

// Oyunu kaydetme fonksiyonu
void save_game(GameBoard *gb, Player players[], int current_player, const char *filename) {
    int i;
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Dosya açılamadı: %s\n", filename);
        return;
    }

    // Boyutu ve tahtadaki durumu dosyaya yazma
    fwrite(&gb->size, sizeof(int), 1, file);
    for (int i = 0; i < gb->size; i++) {
        fwrite(gb->board[i], sizeof(char), gb->size, file);
    }

    // Oyuncu bilgilerini dosyaya yazma
    for (i = 0; i < 2; i++) {
        fwrite(players[i].name, sizeof(char), 50, file);
        fwrite(&players[i].score, sizeof(int), 1, file);
        fwrite(players[i].sets, sizeof(int), 5, file);
    }

    // current_player değişkenini dosyaya yaz (sıranın kimde kaldığını saklıyoruz)
    fwrite(&current_player, sizeof(int), 1, file);

    fclose(file);
    printf("Oyun başarıyla kaydedildi: %s\n", filename);
}

// Kayıtlı oyunu yükleme fonksiyonu
GameBoard* load_game(const char *filename, Player players[], int *current_player) {
    int i;
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Dosya acılamadı: %s\n", filename);
        return NULL;
    }

    int size;
    fread(&size, sizeof(int), 1, file);

    GameBoard *gb = malloc(sizeof(GameBoard));
    gb->size = size;

    gb->board = malloc(size * sizeof(char*));
    for (i = 0; i < size; i++) {
        gb->board[i] = malloc(size * sizeof(char));
        fread(gb->board[i], sizeof(char), size, file);
    }

    // Oyuncu bilgilerini dosyadan okuma
    for (i = 0; i < 2; i++) {
        fread(players[i].name, sizeof(char), 50, file);
        fread(&players[i].score, sizeof(int), 1, file);
        fread(players[i].sets, sizeof(int), 5, file);
    }

    
    fread(current_player, sizeof(int), 1, file);

    fclose(file);
    printf("Oyun başarıyla yüklendi: %s\n", filename);
    return gb;
}

// Oyuncunun puan durumunu gösterme
void display_score(Player *player) {
    printf("\n%s'in puani: %d\n", player->name, player->score);
    printf("Topladigi tas setleri: A=%d, B=%d, C=%d, D=%d, E=%d\n",
           player->sets[0], player->sets[1], player->sets[2], player->sets[3], player->sets[4]);
}

//Oyun kazananı belirleme fonksiyonu
void determine_winner(Player players[], int num_players) {
    int max_sets = 0;
    int max_skippers = 0;
    int i,j;
    Player *winner = NULL;
    int tie_count = 0;  

    for (i = 0; i < num_players; i++) {
        int total_skippers = 0;
        for (j = 0; j < 5; j++) {
            total_skippers += players[i].sets[j];
        }

        if (players[i].score > max_sets) {
            max_sets = players[i].score;
            max_skippers = total_skippers;
            winner = &players[i];
            tie_count = 1;
        } else if (players[i].score == max_sets) {
            if (total_skippers > max_skippers) {
                max_skippers = total_skippers;
                winner = &players[i];
                tie_count = 1;
            } else if (total_skippers == max_skippers) {
                tie_count++;
            }
        }
    }

    if (tie_count > 1) {
        printf("\nOyun berabere bitti.\n");
    } else if (winner) {
        printf("\nKazanan: %s, Puan: %d, Toplam Taş Sayısı: %d\n", winner->name, winner->score, max_skippers);
    }
}

// Bilgisayarıen hamle yapmasını sağlayan fonksiyon
int computer_move(GameBoard *gb, Player *player, Player *opponent) {
    int size = gb->size;
    int directions[4][2] = {{-2, 0}, {2, 0}, {0, -2}, {0, 2}};
    int best_start_row = -1, best_start_col = -1, best_end_row = -1, best_end_col = -1;
    int best_score = -1;
    int best_opponent_score = 10000; // Rakibin kazanabileceği en az taş sayısını tutar

    int center = size / 2;

    // Mevcut tüm hamleleri değerlendirme
    for (int start_row = 0; start_row < size; start_row++) {
        for (int start_col = 0; start_col < size; start_col++) {
            if (gb->board[start_row][start_col] != EMPTY) {
                for (int dir = 0; dir < 4; dir++) {
                    int end_row = start_row + directions[dir][0];
                    int end_col = start_col + directions[dir][1];
                    if (end_row >= 0 && end_row < size && end_col >= 0 && end_col < size) {
                        int mid_row = start_row + directions[dir][0] / 2;
                        int mid_col = start_col + directions[dir][1] / 2;

                        if (gb->board[end_row][end_col] == EMPTY && gb->board[mid_row][mid_col] != EMPTY) {
                            // Geçici tahta durumu oluşturma
                            GameBoard temp_gb;
                            temp_gb.size = gb->size;
                            temp_gb.board = malloc(size * sizeof(char*));
                            for (int i = 0; i < size; i++) {
                                temp_gb.board[i] = malloc(size * sizeof(char));
                                memcpy(temp_gb.board[i], gb->board[i], size * sizeof(char));
                            }

                            
                            Player temp_player = *player;
                            Player temp_opponent = *opponent;

                            // Geçici hamleyi yap
                            make_move(&temp_gb, &temp_player, start_row, start_col, end_row, end_col, 0);

                            // Rakibin en çok taşı alabileceği hamleleri değerlendirme
                            int opponent_best_score = 0;
                            for (int opp_start_row = 0; opp_start_row < size; opp_start_row++) {
                                for (int opp_start_col = 0; opp_start_col < size; opp_start_col++) {
                                    if (temp_gb.board[opp_start_row][opp_start_col] != EMPTY) {
                                        for (int opp_dir = 0; opp_dir < 4; opp_dir++) {
                                            int opp_end_row = opp_start_row + directions[opp_dir][0];
                                            int opp_end_col = opp_start_col + directions[opp_dir][1];
                                            if (opp_end_row >= 0 && opp_end_row < size && opp_end_col >= 0 && opp_end_col < size) {
                                                int opp_mid_row = opp_start_row + directions[opp_dir][0] / 2;
                                                int opp_mid_col = opp_start_col + directions[opp_dir][1] / 2;

                                                if (temp_gb.board[opp_end_row][opp_end_col] == EMPTY && temp_gb.board[opp_mid_row][opp_mid_col] != EMPTY) {
                                                    Player temp_temp_opponent = temp_opponent;
                                                    make_move(&temp_gb, &temp_temp_opponent, opp_start_row, opp_start_col, opp_end_row, opp_end_col, 0);
                                                    opponent_best_score = (temp_temp_opponent.score > opponent_best_score) ? temp_temp_opponent.score : opponent_best_score;
                                                }
                                            }
                                        }
                                    }
                                }
                            }

                            // Tahta Merkezine yakınlığı değerlendirme
                            int start_distance_to_center = abs(start_row - center) + abs(start_col - center);
                            int end_distance_to_center = abs(end_row - center) + abs(end_col - center);
                            int central_weight = 10 * (center - end_distance_to_center);

                            // En iyi hamleyi belirleme
                            if (opponent_best_score < best_opponent_score || 
                               (opponent_best_score == best_opponent_score && (temp_player.score + central_weight) > best_score)) {
                                best_opponent_score = opponent_best_score;
                                best_score = temp_player.score + central_weight;
                                best_start_row = start_row;
                                best_start_col = start_col;
                                best_end_row = end_row;
                                best_end_col = end_col;
                            }

                            // Geçici tahta durumunu serbest bırak
                            for (int i = 0; i < size; i++) {
                                free(temp_gb.board[i]);
                            }
                            free(temp_gb.board);
                        }
                    }
                }
            }
        }
    }

    // En iyi hamleyi uygula
    if (best_start_row != -1 && best_start_col != -1 && best_end_row != -1 && best_end_col != -1) {
        make_move(gb, player, best_start_row, best_start_col, best_end_row, best_end_col, 1);
        printf("\nBilgisayar hamle yaptı: (%d, %d) -> (%d, %d)\n", best_start_row + 1, best_start_col + 1, best_end_row + 1, best_end_col + 1);
        return 1;
    } else {
        printf("\nBilgisayar geçerli bir hamle yapamadı.\n");
        return 0;
    }
}

//Oyun tahtasında yapılabilecek hamle kalıp kalmadığını kontrol etme fonksiyonu 
int has_valid_moves(GameBoard *gb) {
    int size = gb->size;
    int directions[4][2] = {{-2, 0}, {2, 0}, {0, -2}, {0, 2}};
    
    for (int start_row = 0; start_row < size; start_row++) {
        for (int start_col = 0; start_col < size; start_col++) {
            if (gb->board[start_row][start_col] != EMPTY) {
                for (int dir = 0; dir < 4; dir++) {
                    int end_row = start_row + directions[dir][0];
                    int end_col = start_col + directions[dir][1];
                    if (end_row >= 0 && end_row < size && end_col >= 0 && end_col < size) {
                        int mid_row = start_row + directions[dir][0] / 2;
                        int mid_col = start_col + directions[dir][1] / 2;
                        if (gb->board[end_row][end_col] == EMPTY && gb->board[mid_row][mid_col] != EMPTY) {
                            return 1; 
                        }
                    }
                }
            }
        }
    }
    return 0; 
}

int main() {
    int size,i ;
    Stack *undo_stack = create_stack();
    Stack *redo_stack = create_stack();
    GameBoard *gb = NULL;
    int num_players = 2;
    int current_player = 0;  // Hangi oyuncunun sırada olduğunu takip eder
    int game_mode;
    int game_over = 0; // Oyun bitişini kontrol eden bayrak

    // Başlangıç oyun  menüsü
    char menu_choice;
    printf("----- SKIPPITY OYUNUNA HOS GELDINIZ -----\n");
    printf("1. Yeni Oyun\n");
    printf("2. Kaydedilmis Oyunu Yukle\n");
    printf("Seciminizi yapin (1/2): ");
    scanf(" %c", &menu_choice);

    Player players[2];

    if (menu_choice == '2') {
        gb = load_game("skippity_game.dat", players, &current_player);
        game_mode = 1; 
    }

    if (!gb) {
        // Kullanıcıdan tahta boyutunu alma
        do {
            printf("Lutfen tahta boyutunu girin (1-%d): ", MAX_SIZE);
            scanf("%d", &size);
        } while (size < 1 || size > MAX_SIZE);

        gb = create_board(size);

        // Oyuncu bilgilerini alma
        for (i = 0; i < num_players; i++) {
            printf("Oyuncu %d'in ismini girin: ", i + 1);
            scanf("%s", players[i].name);
            players[i].score = 0;
            memset(players[i].sets, 0, sizeof(players[i].sets));
        }

        // Oyun modu
        printf("Oyun modunu secin: 1 - Oyuncu vs Oyuncu, 2 - Oyuncu vs Bilgisayar: ");
        scanf("%d", &game_mode);
    }

    print_board(gb);

    // Oyuncu hamlesini al ve tahtayı güncelle
    int start_row, start_col, end_row, end_col;
    char choice;

    while (!game_over) {
        Player *current = &players[current_player];
        Player *opponent = &players[(current_player + 1) % num_players];
        int skip_turn = 0;

        if (game_mode == 1 || (game_mode == 2 && current_player == 0)) {
            // Oyuncu hamlesi
            printf("\n%s'in sirasi. Hamle icin baslangic ve hedef koordinatlarini girin (baslangic satir, baslangic sutun, hedef satir, hedef sutun): ", current->name);
            scanf("%d %d %d %d", &start_row, &start_col, &end_row, &end_col);

            // Hamle yapmadan önce tahtanın mevcut durumunu ve oyuncu puanlarını undo yığınına ekleme
            push(undo_stack, gb, players);

            if (make_move(gb, current, start_row - 1, start_col - 1, end_row - 1, end_col - 1, 1)) {
                printf("Hamle basarili!\n");
            } else {
                printf("Hamle basarisiz!\n");
            }
        } else if (game_mode == 2 && current_player == 1) {
            // Bilgisayarın  hamlesi
            computer_move(gb, current, opponent);
            current_player = (current_player + 1) % num_players;
            print_board(gb);
            display_score(current);
            skip_turn = 1; // Bilgisayar hamlesi tamamlandıktan sonra kullanıcı hamlesine geçilir.
        }

        if (!skip_turn) {
            // Güncellenmiş tahtayı yazdır ve puan durumunu göster
            print_board(gb);
            display_score(current);

            // Geçerli hamle olup olmadığını kontrol etme
            if (!has_valid_moves(gb)) {
                printf("Tahtada gecerli hamle kalmadı. Oyun sona erdi.\n");
                determine_winner(players, num_players);
                game_over = 1; // Oyun bitti bayrağını set et
            } else {
                // Undo veya redo yapmak ister misiniz?
                printf("Undo (U),Kaydet (K), Cikis (Q) ya da Devam (D) seceneklerinden birini girin: ");
                scanf(" %c", &choice);

                if (choice == 'U' || choice == 'u') {
                    GameState *previous = take(undo_stack);
                    if (previous) {
                        push(redo_stack, gb, players);
                        gb = previous->board;

                        // Oyuncuların puan ve set bilgilerini geri yükleyin
                        strcpy(players[0].name, previous->players[0].name);
                        players[0].score = previous->players[0].score;
                        memcpy(players[0].sets, previous->players[0].sets, sizeof(previous->players[0].sets));

                        strcpy(players[1].name, previous->players[1].name);
                        players[1].score = previous->players[1].score;
                        memcpy(players[1].sets, previous->players[1].sets, sizeof(previous->players[1].sets));

                        print_board(gb);
                        printf("Hamle geri alındı.\n");

                        // Undo işlemi sonrası Redo yapmak isteyip istemediğini sorma 
                        printf("Redo yapmak ister misiniz (E/H)? ");
                        scanf(" %c", &choice);

                        if (choice == 'E' || choice == 'e') {
                            GameState *next = take(redo_stack);
                            if (next) {
                                push(undo_stack, gb, players);
                                gb = next->board;

                                // Oyuncuların puan ve set bilgilerini geri yükleyin
                                strcpy(players[0].name, next->players[0].name);
                                players[0].score = next->players[0].score;
                                memcpy(players[0].sets, next->players[0].sets, sizeof(next->players[0].sets));

                                strcpy(players[1].name, next->players[1].name);
                                players[1].score = next->players[1].score;
                                memcpy(players[1].sets, next->players[1].sets, sizeof(next->players[1].sets));

                                print_board(gb);
                                printf("Hamle tekrar yapıldı.\n");
                                current_player = (current_player + 1) % num_players;
                            } else {
                                printf("Tekrar yapılacak hamle yok.\n");
                            }
                        }
                    } else {
                        printf("Geri alınacak hamle yok.\n");
                    }
                } else if (choice == 'K' || choice == 'k') {
                    current_player = (current_player + 1) % num_players;
                    save_game(gb, players, current_player, "skippity_game.dat");

                    // Oyundan çıkmak isteyip istemediğini sor
                    printf("Oyundan cikmak ister misiniz (E/H)? ");
                    scanf(" %c", &choice);

                    if (choice == 'E' || choice == 'e') {
                        printf("Oyun sonlandırılıyor...\n");
                        
                        my_sleep(3);  // Platformdan bağımsız uyku işlevi
                        game_over = 1; // Oyun bitiş bayrağı
                    }
                } else if (choice == 'Q' || choice == 'q') {
                    printf("Oyun sonlandırılıyor...\n");
                    determine_winner(players, num_players);
                    my_sleep(3);  // Platformdan bağımsız uyku işlevi
                    game_over = 1; 
                } else {
                    // Hamle sırasını değiştirme
                    current_player = (current_player + 1) % num_players;
                }
            }
        }
    }

    // Bellek temizliği yapıyoruz
    clear_stack(undo_stack);
    clear_stack(redo_stack);
    for (int i = 0; i < gb->size; i++) {
        free(gb->board[i]);
    }
    free(gb->board);
    free(gb);

    return 0;
}
