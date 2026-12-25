/*
 * ============================================================
 *   LIBRARY MANAGEMENT SYSTEM
 *   PDC Project - Sequential | OpenMP | POSIX Threads
 *   Parallel & Distributed Computing (PDC) - Ubuntu/GCC
 *
 *   Compile:
 *     gcc -O2 -fopenmp -lpthread library_pdc.c -o library_pdc -lm
 *
 *   Run:
 *     ./library_pdc
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <pthread.h>
#include <omp.h>
#include <unistd.h>
#include <ctype.h>

#define SEP_DOUBLE "="
#define SEP_SINGLE "-"

#define MAX_BOOKS        1000
#define MAX_MEMBERS      200
#define MAX_TITLE        100
#define MAX_AUTHOR       80
#define MAX_ISBN         20
#define MAX_NAME         80
#define MAX_TRANSACTIONS 2000
#define MAX_THREADS      8

typedef struct {
    int    id;
    char   title[MAX_TITLE];
    char   author[MAX_AUTHOR];
    char   isbn[MAX_ISBN];
    char   genre[40];
    int    total_copies;
    int    available_copies;
    float  price;
    int    year;
    int    sold_copies;
    int    is_active;
} Book;

typedef struct {
    int  id;
    char name[MAX_NAME];
    char email[60];
    char phone[20];
    int  books_borrowed;
    int  is_active;
} Member;

typedef struct {
    int   trans_id;
    int   book_id;
    int   member_id;
    char  type[20];
    char  date[30];
    float amount;
} Transaction;

Book        books[MAX_BOOKS];
Member      members[MAX_MEMBERS];
Transaction transactions[MAX_TRANSACTIONS];

int book_count        = 0;
int member_count      = 0;
int transaction_count = 0;

pthread_mutex_t data_mutex = PTHREAD_MUTEX_INITIALIZER;

void clear_screen() { { int _unused = system("clear"); (void)_unused; } }

void print_separator(const char *ch, int len) {
    for (int i = 0; i < len; i++) printf("%s", ch);
    putchar('\n');
}

void get_current_time(char *buf) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buf, 30, "%Y-%m-%d %H:%M:%S", tm_info);
}

double get_time_ms() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6;
}

void seed_data() {
    const char *titles[] = {
        "Introduction to Algorithms","Data Structures in C","Operating Systems",
        "Computer Networks","Database Systems","Artificial Intelligence",
        "Machine Learning","Deep Learning","Python Programming","Java Fundamentals",
        "C Programming Language","Design Patterns","Clean Code","The Pragmatic Programmer",
        "Software Engineering","Compiler Design","Digital Logic","Computer Architecture",
        "Discrete Mathematics","Linear Algebra","Calculus","Statistics for CS",
        "Probability Theory","Numerical Methods","Graph Theory","Cryptography",
        "Cyber Security","Cloud Computing","Distributed Systems","Parallel Computing",
        "Embedded Systems","VLSI Design","Signal Processing","Image Processing",
        "Computer Vision","Natural Language Processing","Robotics","IoT Fundamentals",
        "Blockchain Technology","Quantum Computing"
    };
    const char *authors[] = {
        "Cormen et al.","Robert Sedgewick","Silberschatz","Tanenbaum","Ramakrishnan",
        "Russell & Norvig","Mitchell","Goodfellow","Lutz","Horstmann",
        "Kernighan & Ritchie","Gang of Four","Robert Martin","Hunt & Thomas",
        "Pressman","Aho et al.","Morris Mano","Patterson","Rosen","Strang",
        "Stewart","Wackerly","Papoulis","Burden","Diestel","Stallings",
        "Anderson","Buyya","Coulouris","Kumar","White","Weste","Proakis",
        "Gonzalez","Szeliski","Manning","Siciliano","Hanes","Swan","Nielsen"
    };
    const char *genres[] = {
        "Algorithms","Data Structures","Systems","Networking","Database",
        "AI/ML","AI/ML","AI/ML","Programming","Programming",
        "Programming","Software Eng","Software Eng","Software Eng",
        "Software Eng","Compilers","Hardware","Hardware",
        "Mathematics","Mathematics","Mathematics","Mathematics",
        "Mathematics","Mathematics","Mathematics","Security",
        "Security","Cloud","Distributed","Parallel",
        "Embedded","Hardware","DSP","DSP","Vision",
        "NLP","Robotics","IoT","Blockchain","Quantum"
    };
    int n = (int)(sizeof(titles) / sizeof(titles[0]));
    srand(42);
    for (int i = 0; i < 100 && i < MAX_BOOKS; i++) {
        int idx = i % n;
        books[i].id               = i + 1;
        snprintf(books[i].title,  MAX_TITLE,  "%s (Ed.%d)", titles[idx], (i/n)+1);
        strncpy(books[i].author,  authors[idx], MAX_AUTHOR-1);
        books[i].author[MAX_AUTHOR-1] = '\0';
        snprintf(books[i].isbn,   MAX_ISBN,   "978-%04d-%04d", rand()%9000+1000, rand()%9000+1000);
        strncpy(books[i].genre,   genres[idx], 39);
        books[i].genre[39]        = '\0';
        books[i].total_copies     = rand() % 8 + 2;
        books[i].available_copies = books[i].total_copies;
        books[i].price            = (float)(rand() % 2000 + 500) / 10.0f;
        books[i].year             = 2010 + rand() % 14;
        books[i].sold_copies      = 0;
        books[i].is_active        = 1;
        book_count++;
    }
    const char *names[] = {
        "Ali Hassan","Fatima Malik","Usman Ahmed","Ayesha Khan","Bilal Raza",
        "Sana Iqbal","Tariq Mehmood","Nadia Shah","Zain Butt","Hira Nawaz",
        "Kamran Javed","Sadia Cheema","Asad Murtaza","Rida Fatima","Rameen Babar",
        "Qaim Hussnain","Amna Qureshi","Faisal Awan","Mehwish Siddiqui","Saad Tahir"
    };
    for (int i = 0; i < 20 && i < MAX_MEMBERS; i++) {
        members[i].id             = i + 1;
        strncpy(members[i].name,  names[i], MAX_NAME-1);
        members[i].name[MAX_NAME-1] = '\0';
        snprintf(members[i].email, 60, "member%d@library.pk", i+1);
        snprintf(members[i].phone, 20, "03%02d-%07d", rand()%100, rand()%9000000+1000000);
        members[i].books_borrowed = 0;
        members[i].is_active      = 1;
        member_count++;
    }
}

void print_header(const char *title) {
    clear_screen();
    print_separator(SEP_DOUBLE, 70);
    printf("   LIBRARY MANAGEMENT SYSTEM  -  PDC PROJECT\n");
    printf("   University of Central Punjab | BSAI\n");
    print_separator(SEP_DOUBLE, 70);
    printf("  >> %s\n", title);
    print_separator(SEP_SINGLE, 70);
}

void print_book_row(Book *b) {
    printf("  %-4d %-30s %-18s %-12s %4d  %5.1f\n",
           b->id, b->title, b->author, b->genre,
           b->available_copies, b->price);
}

void print_book_header() {
    printf("  %-4s %-30s %-18s %-12s %4s  %5s\n",
           "ID","Title","Author","Genre","Avl","Price");
    print_separator(SEP_SINGLE, 70);
}

void add_book() {
    print_header("ADD NEW BOOK");
    if (book_count >= MAX_BOOKS) { printf("  Book list is full!\n"); return; }
    Book b;
    memset(&b, 0, sizeof(b));
    b.id        = book_count + 1;
    b.is_active = 1;

    printf("  Title   : ");
    if (fgets(b.title, MAX_TITLE, stdin))
        b.title[strcspn(b.title, "\n")] = 0;
    printf("  Author  : ");
    if (fgets(b.author, MAX_AUTHOR, stdin))
        b.author[strcspn(b.author, "\n")] = 0;
    printf("  ISBN    : ");
    if (fgets(b.isbn, MAX_ISBN, stdin))
        b.isbn[strcspn(b.isbn, "\n")] = 0;
    printf("  Genre   : ");
    if (fgets(b.genre, 40, stdin))
        b.genre[strcspn(b.genre, "\n")] = 0;
    printf("  Copies  : ");
    if (scanf("%d", &b.total_copies) != 1) b.total_copies = 1;
    getchar();
    printf("  Price   : ");
    if (scanf("%f", &b.price) != 1) b.price = 0.0f;
    getchar();
    printf("  Year    : ");
    if (scanf("%d", &b.year) != 1) b.year = 2024;
    getchar();

    b.available_copies = b.total_copies;
    books[book_count++] = b;
    printf("\n  Book added! (ID: %d)\n", b.id);
}

void view_books() {
    print_header("ALL BOOKS");
    print_book_header();
    int shown = 0;
    for (int i = 0; i < book_count; i++)
        if (books[i].is_active) { print_book_row(&books[i]); shown++; }
    printf("\n  Total Active Books: %d\n", shown);
}

void search_book() {
    print_header("SEARCH BOOK");
    printf("  Enter title/author/genre keyword: ");
    char kw[80];
    if (fgets(kw, 80, stdin))
        kw[strcspn(kw, "\n")] = 0;

    char kw_lower[80];
    int klen = (int)strlen(kw);
    for (int i = 0; i <= klen; i++)
        kw_lower[i] = (char)tolower((unsigned char)kw[i]);

    print_book_header();
    int found = 0;
    for (int i = 0; i < book_count; i++) {
        if (!books[i].is_active) continue;
        char tmp[300];
        snprintf(tmp, 300, "%s %s %s", books[i].title, books[i].author, books[i].genre);
        for (int j = 0; tmp[j]; j++) tmp[j] = (char)tolower((unsigned char)tmp[j]);
        if (strstr(tmp, kw_lower)) { print_book_row(&books[i]); found++; }
    }
    printf("\n  Found: %d result(s)\n", found);
}

void borrow_book() {
    print_header("BORROW BOOK");
    int bid = 0, mid = 0;
    printf("  Book ID   : ");
    if (scanf("%d", &bid) != 1) { getchar(); printf("\n  Invalid input.\n"); return; }
    getchar();
    printf("  Member ID : ");
    if (scanf("%d", &mid) != 1) { getchar(); printf("\n  Invalid input.\n"); return; }
    getchar();

    Book   *b = NULL;
    Member *m = NULL;
    for (int i = 0; i < book_count;   i++) if (books[i].id   == bid && books[i].is_active)   b = &books[i];
    for (int i = 0; i < member_count; i++) if (members[i].id == mid && members[i].is_active) m = &members[i];

    if (!b) { printf("\n  Book not found.\n"); return; }
    if (!m) { printf("\n  Member not found.\n"); return; }
    if (b->available_copies <= 0) { printf("\n  No copies available.\n"); return; }

    b->available_copies--;
    m->books_borrowed++;

    Transaction t;
    t.trans_id  = transaction_count + 1;
    t.book_id   = bid;
    t.member_id = mid;
    strcpy(t.type, "BORROW");
    get_current_time(t.date);
    t.amount = 0;
    transactions[transaction_count++] = t;
    printf("\n  '%s' borrowed by %s\n", b->title, m->name);
}

void return_book() {
    print_header("RETURN BOOK");
    int bid = 0, mid = 0;
    printf("  Book ID   : ");
    if (scanf("%d", &bid) != 1) { getchar(); printf("\n  Invalid input.\n"); return; }
    getchar();
    printf("  Member ID : ");
    if (scanf("%d", &mid) != 1) { getchar(); printf("\n  Invalid input.\n"); return; }
    getchar();

    Book   *b = NULL;
    Member *m = NULL;
    for (int i = 0; i < book_count;   i++) if (books[i].id == bid) b = &books[i];
    for (int i = 0; i < member_count; i++) if (members[i].id == mid) m = &members[i];

    if (!b || !m) { printf("\n  Book or Member not found.\n"); return; }
    if (b->available_copies >= b->total_copies) { printf("\n  All copies already returned.\n"); return; }

    b->available_copies++;
    if (m->books_borrowed > 0) m->books_borrowed--;

    Transaction t;
    t.trans_id  = transaction_count + 1;
    t.book_id   = bid;
    t.member_id = mid;
    strcpy(t.type, "RETURN");
    get_current_time(t.date);
    t.amount = 0;
    transactions[transaction_count++] = t;
    printf("\n  '%s' returned by %s\n", b->title, m->name);
}

void sell_book() {
    print_header("SELL BOOK");
    int bid = 0, qty = 0;
    printf("  Book ID  : ");
    if (scanf("%d", &bid) != 1) { getchar(); printf("\n  Invalid input.\n"); return; }
    getchar();
    printf("  Quantity : ");
    if (scanf("%d", &qty) != 1) { getchar(); printf("\n  Invalid input.\n"); return; }
    getchar();

    Book *b = NULL;
    for (int i = 0; i < book_count; i++)
        if (books[i].id == bid && books[i].is_active) b = &books[i];

    if (!b) { printf("\n  Book not found.\n"); return; }
    if (b->available_copies < qty) { printf("\n  Only %d copies available.\n", b->available_copies); return; }

    b->available_copies -= qty;
    b->sold_copies      += qty;
    float total = (float)qty * b->price;

    Transaction t;
    t.trans_id  = transaction_count + 1;
    t.book_id   = bid;
    t.member_id = 0;
    strcpy(t.type, "SELL");
    get_current_time(t.date);
    t.amount = total;
    transactions[transaction_count++] = t;
    printf("\n  %d copy/copies of '%s' sold.  Revenue: PKR %.2f\n", qty, b->title, total);
}

void books_sold_report() {
    print_header("BOOKS SOLD REPORT");
    printf("  %-4s %-35s %-15s %8s %10s\n","ID","Title","Author","Sold","Revenue");
    print_separator(SEP_SINGLE, 70);
    float grand_total = 0;
    int total_sold = 0;
    for (int i = 0; i < book_count; i++) {
        if (books[i].sold_copies > 0) {
            float rev = (float)books[i].sold_copies * books[i].price;
            printf("  %-4d %-35s %-15s %8d %10.2f\n",
                   books[i].id, books[i].title, books[i].author,
                   books[i].sold_copies, rev);
            grand_total += rev;
            total_sold  += books[i].sold_copies;
        }
    }
    print_separator(SEP_SINGLE, 70);
    printf("  Total Copies Sold: %d   |  Total Revenue: PKR %.2f\n", total_sold, grand_total);
}

void view_transactions() {
    print_header("TRANSACTION HISTORY");
    printf("  %-6s %-8s %-8s %-10s %-22s %10s\n",
           "TxID","BookID","MemID","Type","Date","Amount");
    print_separator(SEP_SINGLE, 70);
    for (int i = 0; i < transaction_count; i++) {
        Transaction *t = &transactions[i];
        printf("  %-6d %-8d %-8d %-10s %-22s %10.2f\n",
               t->trans_id, t->book_id, t->member_id,
               t->type, t->date, t->amount);
    }
    printf("\n  Total Transactions: %d\n", transaction_count);
}

void available_books() {
    print_header("AVAILABLE BOOKS (Copies > 0)");
    print_book_header();
    for (int i = 0; i < book_count; i++)
        if (books[i].is_active && books[i].available_copies > 0)
            print_book_row(&books[i]);
}

void add_member() {
    print_header("ADD MEMBER");
    if (member_count >= MAX_MEMBERS) { printf("  Member list full!\n"); return; }
    Member m;
    memset(&m, 0, sizeof(m));
    m.id        = member_count + 1;
    m.is_active = 1;

    printf("  Name  : ");
    if (fgets(m.name, MAX_NAME, stdin))
        m.name[strcspn(m.name, "\n")] = 0;
    printf("  Email : ");
    if (fgets(m.email, 60, stdin))
        m.email[strcspn(m.email, "\n")] = 0;
    printf("  Phone : ");
    if (fgets(m.phone, 20, stdin))
        m.phone[strcspn(m.phone, "\n")] = 0;

    members[member_count++] = m;
    printf("\n  Member registered! (ID: %d)\n", m.id);
}

void view_members() {
    print_header("ALL MEMBERS");
    printf("  %-4s %-25s %-30s %-15s %8s\n","ID","Name","Email","Phone","Borrowed");
    print_separator(SEP_SINGLE, 70);
    for (int i = 0; i < member_count; i++) {
        if (members[i].is_active)
            printf("  %-4d %-25s %-30s %-15s %8d\n",
                   members[i].id, members[i].name,
                   members[i].email, members[i].phone,
                   members[i].books_borrowed);
    }
}

/* ── PDC Computations ── */
#define WORK_FACTOR 200000

typedef struct { int book_idx; float score; } BookScore;
BookScore scores[MAX_BOOKS];

float compute_score(Book *b) {
    double acc = 0.0;
    for (int w = 0; w < WORK_FACTOR; w++)
        acc += sin(b->price * w * 0.0001) * cos(b->year + w * 0.001);
    return (float)(b->sold_copies * 10.0
                 + (b->total_copies - b->available_copies) * 5.0
                 + fabs(acc) * 0.0001
                 + (2024 - b->year) * 0.5);
}

double run_sequential() {
    double t_start = get_time_ms();
    for (int i = 0; i < book_count; i++) {
        scores[i].book_idx = i;
        scores[i].score    = compute_score(&books[i]);
    }
    return get_time_ms() - t_start;
}

double run_openmp(int num_threads) {
    omp_set_num_threads(num_threads);
    double t_start = get_time_ms();
    #pragma omp parallel for schedule(dynamic, 4)
    for (int i = 0; i < book_count; i++) {
        scores[i].book_idx = i;
        scores[i].score    = compute_score(&books[i]);
    }
    return get_time_ms() - t_start;
}

typedef struct { int start; int end; } ThreadArgs;

void *posix_worker(void *arg) {
    ThreadArgs *ta = (ThreadArgs *)arg;
    for (int i = ta->start; i < ta->end; i++) {
        float s = compute_score(&books[i]);
        pthread_mutex_lock(&data_mutex);
        scores[i].book_idx = i;
        scores[i].score    = s;
        pthread_mutex_unlock(&data_mutex);
    }
    return NULL;
}

double run_posix(int num_threads) {
    pthread_t  threads[MAX_THREADS];
    ThreadArgs args[MAX_THREADS];
    int chunk = book_count / num_threads;
    double t_start = get_time_ms();
    for (int t = 0; t < num_threads; t++) {
        args[t].start = t * chunk;
        args[t].end   = (t == num_threads - 1) ? book_count : (t + 1) * chunk;
        pthread_create(&threads[t], NULL, posix_worker, &args[t]);
    }
    for (int t = 0; t < num_threads; t++) pthread_join(threads[t], NULL);
    return get_time_ms() - t_start;
}

void pdc_performance_analysis() {
    print_header("PDC PERFORMANCE ANALYSIS");
    printf("\n  Computing popularity scores for %d books...\n\n", book_count);
    printf("  [Each run applies heavy math (sin/cos loops) per book]\n\n");

    printf("  [1/4] Running SEQUENTIAL ...\n");
    double t_seq   = run_sequential();
    printf("  [2/4] Running OpenMP  (2 threads) ...\n");
    double t_omp2  = run_openmp(2);
    printf("  [3/4] Running OpenMP  (4 threads) ...\n");
    double t_omp4  = run_openmp(4);
    printf("  [4/4] Running POSIX   (4 threads) ...\n");
    double t_posix = run_posix(4);

    printf("\n");
    print_separator(SEP_DOUBLE, 70);
    printf("  %-28s %12s %10s %10s\n", "Method", "Time (ms)", "Speedup", "Efficiency");
    print_separator(SEP_SINGLE, 70);

    struct { const char *name; double t; int thr; } runs[] = {
        {"Sequential (1 thread)",  t_seq,   1},
        {"OpenMP    (2 threads)",  t_omp2,  2},
        {"OpenMP    (4 threads)",  t_omp4,  4},
        {"POSIX     (4 threads)",  t_posix, 4},
    };
    int rn = (int)(sizeof(runs)/sizeof(runs[0]));
    for (int i = 0; i < rn; i++) {
        double speedup    = t_seq / runs[i].t;
        double efficiency = speedup / runs[i].thr * 100.0;
        printf("  %-28s %12.3f %10.3fx %9.1f%%\n",
               runs[i].name, runs[i].t, speedup, efficiency);
    }
    print_separator(SEP_DOUBLE, 70);

    double p = 0.90;
    printf("\n  Amdahl's Law Theoretical Speedups (p = %.0f%% parallel):\n", p*100);
    int cores[] = {1,2,4,8,16};
    for (int i = 0; i < 5; i++) {
        double s = 1.0 / ((1-p) + p/cores[i]);
        printf("    %2d core(s): theoretical max speedup = %.3fx\n", cores[i], s);
    }

    for (int i = 1; i < book_count; i++) {
        BookScore key = scores[i];
        int j = i - 1;
        while (j >= 0 && scores[j].score < key.score) { scores[j+1] = scores[j]; j--; }
        scores[j+1] = key;
    }
    printf("\n  Top 5 Books by Computed Popularity Score:\n");
    print_separator(SEP_SINGLE, 70);
    printf("  %-4s %-35s %-15s %10s\n","Rank","Title","Author","Score");
    print_separator(SEP_SINGLE, 70);
    for (int i = 0; i < 5 && i < book_count; i++) {
        Book *b = &books[scores[i].book_idx];
        printf("  #%-3d %-35s %-15s %10.4f\n", i+1, b->title, b->author, scores[i].score);
    }
}

typedef struct {
    char keyword[80];
    int  start, end;
    int  found_ids[MAX_BOOKS];
    int  found_count;
} SearchArgs;

void *parallel_search_worker(void *arg) {
    SearchArgs *sa = (SearchArgs *)arg;
    sa->found_count = 0;
    char kw[80];
    strncpy(kw, sa->keyword, 79);
    kw[79] = '\0';
    for (int j = 0; kw[j]; j++) kw[j] = (char)tolower((unsigned char)kw[j]);
    for (int i = sa->start; i < sa->end; i++) {
        if (!books[i].is_active) continue;
        char tmp[300];
        snprintf(tmp, 300, "%s %s %s", books[i].title, books[i].author, books[i].genre);
        for (int j = 0; tmp[j]; j++) tmp[j] = (char)tolower((unsigned char)tmp[j]);
        if (strstr(tmp, kw)) sa->found_ids[sa->found_count++] = i;
    }
    return NULL;
}

void parallel_search_demo() {
    print_header("PARALLEL SEARCH DEMO (POSIX Threads)");
    printf("  Enter keyword to search: ");
    char kw[80];
    if (fgets(kw, 80, stdin))
        kw[strcspn(kw, "\n")] = 0;

    int num_threads = 4;
    pthread_t  threads[MAX_THREADS];
    SearchArgs sargs[MAX_THREADS];
    int chunk = book_count / num_threads;

    double t_start = get_time_ms();
    for (int t = 0; t < num_threads; t++) {
        sargs[t].start = t * chunk;
        sargs[t].end   = (t == num_threads-1) ? book_count : (t+1)*chunk;
        strncpy(sargs[t].keyword, kw, 79);
        sargs[t].keyword[79] = '\0';
        pthread_create(&threads[t], NULL, parallel_search_worker, &sargs[t]);
    }
    for (int t = 0; t < num_threads; t++) pthread_join(threads[t], NULL);
    double elapsed = get_time_ms() - t_start;

    print_book_header();
    int total_found = 0;
    for (int t = 0; t < num_threads; t++)
        for (int j = 0; j < sargs[t].found_count; j++) {
            print_book_row(&books[sargs[t].found_ids[j]]);
            total_found++;
        }
    printf("\n  Found: %d result(s)  |  Time: %.3f ms  |  Threads: %d\n",
           total_found, elapsed, num_threads);
}

void print_main_menu() {
    print_header("MAIN MENU");
    printf("\n");
    printf("  +==================================================+\n");
    printf("  |           BOOK OPERATIONS                        |\n");
    printf("  +==================================================+\n");
    printf("  |  1. Add New Book          2. View All Books      |\n");
    printf("  |  3. Search Book           4. Available Books     |\n");
    printf("  |  5. Borrow Book           6. Return Book         |\n");
    printf("  |  7. Sell Book             8. Books Sold Report   |\n");
    printf("  +==================================================+\n");
    printf("  |           MEMBER OPERATIONS                      |\n");
    printf("  +==================================================+\n");
    printf("  |  9. Add Member           10. View All Members    |\n");
    printf("  | 11. View Transactions                            |\n");
    printf("  +==================================================+\n");
    printf("  |           PDC PARALLEL COMPUTING                 |\n");
    printf("  +==================================================+\n");
    printf("  | 12. Performance Analysis  (Seq/OpenMP/POSIX)     |\n");
    printf("  | 13. Parallel Book Search  (POSIX Threads)        |\n");
    printf("  +==================================================+\n");
    printf("  |  0. EXIT                                         |\n");
    printf("  +==================================================+\n");
    printf("\n  Enter choice: ");
}

int main() {
    printf("\n  Initializing Library System with demo data...\n");
    seed_data();
    printf("  %d books and %d members loaded.\n", book_count, member_count);
    sleep(1);

    int choice;
    do {
        print_main_menu();
        if (scanf("%d", &choice) != 1) { getchar(); choice = -1; continue; }
        getchar();
        printf("\n");
        switch (choice) {
            case  1: add_book();                 break;
            case  2: view_books();               break;
            case  3: search_book();              break;
            case  4: available_books();          break;
            case  5: borrow_book();              break;
            case  6: return_book();              break;
            case  7: sell_book();                break;
            case  8: books_sold_report();        break;
            case  9: add_member();               break;
            case 10: view_members();             break;
            case 11: view_transactions();        break;
            case 12: pdc_performance_analysis(); break;
            case 13: parallel_search_demo();     break;
            case  0: printf("  Goodbye!\n");     break;
            default: printf("  Invalid option.\n");
        }
        if (choice != 0) {
            printf("\n  Press ENTER to continue...");
            getchar();
        }
    } while (choice != 0);

    pthread_mutex_destroy(&data_mutex);
    return 0;
}
