#include <iostream>
#include <iomanip>
using namespace std;

const int MAX_MOH = 20;
const int MAX_REQ = 16;
const int MAX_ROWS = 25;
const int MAX_COLS = 30;
const int MAX_BASINS = 750;
const int MAX_RES = 10;
const int MAX_PIPES = 45;
const int LINE_SIZE = 101;
const int MAX_WORDS = 50;
const int REPORT_SIZE = 1500;

const int NUM_PARAMS = 13;
const int P_N = 0, P_PCT = 1, P_VAR = 2, P_M = 3, P_Q = 4, P_R = 5, P_C = 6,
          P_SM = 7, P_DIR = 8, P_KW = 9, P_KB = 10, P_NR = 11, P_K = 12;

const int NUM_FIELDS = 8;
const int F_TYPE = 0, F_SIZE = 1, F_LETTER1 = 2, F_LETTER2 = 3, F_NUMBER = 4,
          F_ROW = 5, F_COL = 6, F_DEMAND = 7;

const char TYPE_LETTER[5] = {'?', 'H', 'S', 'R', 'F'};
const int SIZE_LOW[5] = {0, 50, 200, 300, 5};
const int SIZE_HIGH[5] = {0, 400, 1500, 6000, 60};
const int LITRES_PER_UNIT[5] = {0, 120, 20, 75, 3000};

const int S_PRIORITY = 0, S_LITRES = 1, S_CALLS = 2;

const int CELL_NORMAL = 0, CELL_WELL = 1, CELL_ROCK = 2;
const int NUM_BFIELDS = 6;
const int B_ROW = 0, B_COL = 1, B_HEIGHT = 2, B_IS_WELL = 3, B_CELLS = 4, B_WATER = 5;
const char DIR_ORDER[8][5] = {"NESW", "ESWN", "SWNE", "WNES", "NWSE", "WSEN", "SENW", "ENWS"};

const long long WALK_MOD = 1000003;

const int CMD_ID = 1, CMD_PARAMS = 2, CMD_PEOPLE = 3, CMD_SHARE = 4, CMD_TANKER = 5,
          CMD_MAP = 6, CMD_PIPES = 7, CMD_REPORT = 8, CMD_FIND = 9, CMD_TESTMAP = 10,
          CMD_TESTPIPES = 11, CMD_ALL = 12, CMD_SIGN = 13, CMD_HELP = 14, CMD_QUIT = 15;
const char CMD_NAME[16][10] = {"", "ID", "PARAMS", "PEOPLE", "SHARE", "TANKER", "MAP",
                               "PIPES", "REPORT", "FIND", "TESTMAP", "TESTPIPES",
                               "ALL", "SIGN", "HELP", "QUIT"};

// Gives x without its minus sign.
int absolute(int x) {
    if (x < 0)
        return -x;
    return x;
}

// Mixes one more number x into the running signature S (the rule from the assignment).
void addToSignature(long long &S, long long x) {
    S = (S * 31 + x) % 1000000007;
}

// Adds the first n numbers of an array to the signature, one after the other.
void addArrayToSignature(long long &sig, int n, long long a[]) {
    for (int i = 0; i < n; i++)
        addToSignature(sig, a[i]);
}

// Sorts the numbers 0 to n-1 by key[], smallest first (insertion sort); equal keys keep their order.
void sortIndices(int n, long long key[], int order[]) {
    for (int i = 0; i < n; i++)
        order[i] = i;
    for (int i = 1; i < n; i++) {
        int current = order[i];
        int j = i - 1;
        while (j >= 0 && key[order[j]] > key[current]) {
            order[j + 1] = order[j];
            j--;
        }
        order[j + 1] = current;
    }
}

// Counts the characters of a text.
int textLength(const char s[]) {
    int n = 0;
    while (s[n] != '\0')
        n++;
    return n;
}

// Compares two texts: 0 if equal, negative if a is first, positive if b is first.
int textCompare(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i])
        i++;
    return a[i] - b[i];
}

// Copies the text "from" into the array "to".
void textCopy(const char from[], char to[]) {
    int i = 0;
    while (from[i] != '\0') {
        to[i] = from[i];
        i++;
    }
    to[i] = '\0';
}

// Changes every small letter in the text to a capital letter.
void toUpper(char s[]) {
    for (int i = 0; s[i] != '\0'; i++)
        if (s[i] >= 'a' && s[i] <= 'z')
            s[i] = s[i] - 'a' + 'A';
}

// Cuts a line into words (separated by spaces); returns how many words there are.
int splitWords(const char line[], char words[][LINE_SIZE]) {
    int count = 0, length = 0, inWord = 0;
    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] > ' ') {
            if (inWord == 0 && count < MAX_WORDS) {
                inWord = 1;
                length = 0;
                count++;
            }
            if (inWord == 1) {
                words[count - 1][length] = line[i];
                length++;
                words[count - 1][length] = '\0';
            }
        } else
            inWord = 0;
    }
    return count;
}

// Turns a text of 1 to 9 digits into a number. ok becomes 0 if the text is not like that.
void textToNumber(const char s[], long long &value, int &ok) {
    int length = textLength(s);
    value = 0;
    ok = 1;
    if (length < 1 || length > 9)
        ok = 0;
    for (int i = 0; i < length && ok == 1; i++) {
        if (s[i] < '0' || s[i] > '9')
            ok = 0;
        else
            value = value * 10 + (s[i] - '0');
    }
}

// Reads one line of input (at most 100 characters). Returns 0 when the input has ended.
int readLine(char line[]) {
    line[0] = '\0';
    if (!cin.getline(line, LINE_SIZE)) {
        if (cin.eof())
            return 0;
        cin.clear();
        cin.ignore(10000, '\n');
    }
    int length = textLength(line);
    while (length > 0 && line[length - 1] == '\r') {
        line[length - 1] = '\0';
        length--;
    }
    return 1;
}

// Moves the generator to its next state and gives back that state.
long long nextRandom(long long &state) {
    state = (state * 48271) % 2147483647;
    return state;
}

// Gives a random whole number from lo to hi (both included).
long long rnd(long long &state, long long lo, long long hi) {
    return lo + nextRandom(state) % (hi - lo + 1);
}

// Starts random numbers for part p: sets the state from the ID, then 10 warm-up calls.
void startPart(long long &state, int id, int p) {
    state = (long long)id * 10 + p;
    for (int i = 0; i < 10; i++)
        nextRandom(state);
}

// Works out the 13 parameters from the ID, in the order of the table.
void computeParameters(int id, int par[]) {
    par[P_N]   = 12 + id % 7;
    par[P_PCT] = 40 + id % 31;
    par[P_VAR] = id % 2;
    par[P_M]   = 10 + id % 6;
    par[P_Q]   = 12000 + 500 * (id % 13);
    par[P_R]   = 12 + id % 5;
    par[P_C]   = 16 + (id / 10) % 7;
    par[P_SM]  = 5 + (id / 100) % 3;
    par[P_DIR] = id % 8;
    par[P_KW]  = 2 + (id / 1000) % 3;
    par[P_KB]  = 3 + (id / 10000) % 4;
    par[P_NR]  = 6 + (id / 7) % 3;
    par[P_K]   = 20 + id % 11;
}

// Prints the 13 parameters on three lines.
void printParameters(int par[]) {
    cout << "N=" << par[P_N] << " PCT=" << par[P_PCT] << " VAR=" << par[P_VAR]
         << " M=" << par[P_M] << " Q=" << par[P_Q] << endl;
    cout << "R=" << par[P_R] << " C=" << par[P_C] << " SM=" << par[P_SM]
         << " DIR=" << par[P_DIR] << " KW=" << par[P_KW] << endl;
    cout << "KB=" << par[P_KB] << " NR=" << par[P_NR] << " K=" << par[P_K] << endl;
}

// Part 0: the signature adds the 13 parameters. Prints only when show is 1.
void runPart0(int par[], int show, long long &sig) {
    sig = 0;
    for (int i = 0; i < NUM_PARAMS; i++)
        addToSignature(sig, par[i]);
    if (show == 1) {
        printParameters(par);
        cout << "P0 SIGNATURE = " << sig << endl;
    }
}

// Turns the first dice roll (1 to 100) into a type number: H=1, S=2, R=3, F=4.
int typeFromRoll(int roll) {
    if (roll <= 8)
        return 1;
    if (roll <= 20)
        return 2;
    if (roll <= 40)
        return 4;
    return 3;
}

// Says 1 if one of the first "count" mohallas already has this code, otherwise 0.
int codeIsUsed(long long people[][NUM_FIELDS], int count, long long l1, long long l2,
               long long num) {
    for (int j = 0; j < count; j++)
        if (people[j][F_LETTER1] == l1 && people[j][F_LETTER2] == l2 && people[j][F_NUMBER] == num)
            return 1;
    return 0;
}

// Draws a code for mohalla i; if it is already used, draws all three parts again.
void makeCode(long long &state, long long people[][NUM_FIELDS], int i) {
    long long l1, l2, num;
    do {
        l1 = 'A' + rnd(state, 0, 25);
        l2 = 'A' + rnd(state, 0, 25);
        num = rnd(state, 100, 999);
    } while (codeIsUsed(people, i, l1, l2, num) == 1);
    people[i][F_LETTER1] = l1;
    people[i][F_LETTER2] = l2;
    people[i][F_NUMBER] = num;
}

// Makes mohalla i: type, size, code, location and daily demand (in this exact order).
void makeMohalla(long long &state, long long people[][NUM_FIELDS], int i) {
    int type = typeFromRoll(rnd(state, 1, 100));
    people[i][F_TYPE] = type;
    people[i][F_SIZE] = rnd(state, SIZE_LOW[type], SIZE_HIGH[type]);
    makeCode(state, people, i);
    people[i][F_ROW] = rnd(state, 0, 99);
    people[i][F_COL] = rnd(state, 0, 99);
    people[i][F_DEMAND] = people[i][F_SIZE] * LITRES_PER_UNIT[type];
}

// Makes all n mohallas with the random numbers of Part 1.
void makePeople(int id, int n, long long people[][NUM_FIELDS]) {
    long long state;
    startPart(state, id, 1);
    for (int i = 0; i < n; i++)
        makeMohalla(state, people, i);
}

// Counts the mohallas of one type and adds up their demand (two answers by reference).
void typeTotals(int n, long long people[][NUM_FIELDS], int type, int &count, long long &total) {
    count = 0;
    total = 0;
    for (int i = 0; i < n; i++)
        if (people[i][F_TYPE] == type) {
            count++;
            total = total + people[i][F_DEMAND];
        }
}

// Adds up the demand of all mohallas: the valley total D (answer by reference).
void totalDemand(int n, long long people[][NUM_FIELDS], long long &D) {
    D = 0;
    for (int i = 0; i < n; i++)
        D = D + people[i][F_DEMAND];
}

// Copies the demand of every mohalla into a simple array.
void getDemands(int n, long long people[][NUM_FIELDS], long long demand[]) {
    for (int i = 0; i < n; i++)
        demand[i] = people[i][F_DEMAND];
}

// Part 1 signature: for every mohalla its facts, then at the end the total D.
void part1Signature(int n, long long people[][NUM_FIELDS], long long &sig) {
    long long D, num;
    sig = 0;
    for (int i = 0; i < n; i++) {
        num = people[i][F_NUMBER];
        addToSignature(sig, people[i][F_TYPE]);
        addToSignature(sig, people[i][F_SIZE]);
        addToSignature(sig, people[i][F_LETTER1]);
        addToSignature(sig, people[i][F_LETTER2]);
        addToSignature(sig, '-');
        addToSignature(sig, '0' + num / 100);
        addToSignature(sig, '0' + num / 10 % 10);
        addToSignature(sig, '0' + num % 10);
        addToSignature(sig, people[i][F_ROW]);
        addToSignature(sig, people[i][F_COL]);
        addToSignature(sig, people[i][F_DEMAND]);
    }
    totalDemand(n, people, D);
    addToSignature(sig, D);
}

// Prints one table row for mohalla i.
void printPerson(long long people[][NUM_FIELDS], int i) {
    cout << setw(3) << i + 1 << "  "
         << (char)people[i][F_LETTER1] << (char)people[i][F_LETTER2] << '-'
         << people[i][F_NUMBER] << "  " << TYPE_LETTER[people[i][F_TYPE]]
         << setw(6) << people[i][F_SIZE] << setw(9) << people[i][F_DEMAND]
         << "  (" << people[i][F_ROW] << "," << people[i][F_COL] << ")" << endl;
}

// Prints the table, the number and total demand of each type, and the valley total.
void printPeople(int n, long long people[][NUM_FIELDS]) {
    int count;
    long long total, D;
    cout << " No  Code    Type  Size   Demand  Location" << endl;
    for (int i = 0; i < n; i++)
        printPerson(people, i);
    for (int type = 1; type <= 4; type++) {
        typeTotals(n, people, type, count, total);
        cout << "Type " << TYPE_LETTER[type] << ": " << count
             << " mohallas, total demand " << total << endl;
    }
    totalDemand(n, people, D);
    cout << "Total demand D = " << D << endl;
}

// Part 1: makes the people and the signature. Prints only when show is 1.
void runPart1(int id, int par[], int show, long long &sig) {
    long long people[MAX_MOH][NUM_FIELDS];
    makePeople(id, par[P_N], people);
    part1Signature(par[P_N], people, sig);
    if (show == 1) {
        printPeople(par[P_N], people);
        cout << "P1 SIGNATURE = " << sig << endl;
    }
}

// Makes the Policy A serving order: H, S, R, F; inside a type by demand, direction set by var.
void makeServingOrder(int n, long long people[][NUM_FIELDS], int var, int order[]) {
    long long key[MAX_MOH];
    for (int i = 0; i < n; i++) {
        if (var == 0)
            key[i] = people[i][F_TYPE] * 100000000 + people[i][F_DEMAND];
        else
            key[i] = people[i][F_TYPE] * 100000000 + (99999999 - people[i][F_DEMAND]);
    }
    sortIndices(n, key, order);
}

// Policy A: go down the serving order; full demand while water is left, then the rest gets 0.
void policyA(int n, long long demand[], int order[], long long V, long long got[]) {
    long long left = V;
    for (int p = 0; p < n; p++) {
        int i = order[p];
        if (left >= demand[i])
            got[i] = demand[i];
        else
            got[i] = left;
        left = left - got[i];
    }
}

// Policy B: the same share for everybody, extra litres go to the largest remainders.
void policyB(int n, long long demand[], long long D, long long V, long long got[]) {
    long long remainder[MAX_MOH], left = V;
    for (int i = 0; i < n; i++) {
        got[i] = V * demand[i] / D;
        remainder[i] = V * demand[i] % D;
        left = left - got[i];
    }
    while (left > 0) {
        int best = 0;
        for (int i = 1; i < n; i++)
            if (remainder[i] > remainder[best])
                best = i;
        got[best]++;
        remainder[best] = -1;
        left--;
    }
}

// Policy C (mine): smallest demands first, each gets an equal share of the water left, up to its demand.
void policyC(int n, long long demand[], long long V, long long got[]) {
    int order[MAX_MOH];
    long long left = V;
    sortIndices(n, demand, order);
    for (int p = 0; p < n; p++) {
        int i = order[p];
        long long share = left / (n - p);
        if (demand[i] < share)
            got[i] = demand[i];
        else
            got[i] = share;
        left = left - got[i];
    }
}

// Makes a copy of the demands sorted from small to large (for searching).
void makeSortedDemands(int n, long long demand[], long long sorted[]) {
    int order[MAX_MOH];
    sortIndices(n, demand, order);
    for (int i = 0; i < n; i++)
        sorted[i] = demand[order[i]];
}

// The four measures of one policy (four answers by reference).
void measures(int n, long long demand[], long long got[],
              int &full, int &zero, long long &minPercent, long long &avgPercent) {
    long long sum = 0;
    full = 0;
    zero = 0;
    minPercent = got[0] * 100 / demand[0];
    for (int i = 0; i < n; i++) {
        long long percent = got[i] * 100 / demand[i];
        if (got[i] == demand[i])
            full++;
        if (got[i] == 0)
            zero++;
        if (percent < minPercent)
            minPercent = percent;
        sum = sum + percent;
    }
    avgPercent = sum / n;
}

// Binary search: how many sorted demands are at most X, and how many comparisons it used.
void binaryCount(int n, long long sorted[], long long X, int &answer, int &comparisons) {
    int lo = 0, hi = n;
    comparisons = 0;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        comparisons++;
        if (sorted[mid] <= X)
            lo = mid + 1;
        else
            hi = mid;
    }
    answer = lo;
}

// Linear search: the same count, found by walking from the start. Counts comparisons.
void linearCount(int n, long long sorted[], long long X, int &answer, int &comparisons) {
    int pos = 0, stop = 0;
    comparisons = 0;
    while (pos < n && stop == 0) {
        comparisons++;
        if (sorted[pos] > X)
            stop = 1;
        else
            pos++;
    }
    answer = pos;
}

// Gives the k-th search value: X1 = V / N, X2 = 50000, X3 = 250000.
long long getX(int k, long long V, int n) {
    if (k == 0)
        return V / n;
    if (k == 1)
        return 50000;
    return 250000;
}

// Adds the four measures of one policy to the signature.
void addMeasuresToSignature(long long &sig, int n, long long demand[], long long got[]) {
    int full, zero;
    long long minPercent, avgPercent;
    measures(n, demand, got, full, zero, minPercent, avgPercent);
    addToSignature(sig, full);
    addToSignature(sig, zero);
    addToSignature(sig, minPercent);
    addToSignature(sig, avgPercent);
}

// Part 2 signature (Policy C is not in it).
void part2Signature(int n, long long V, long long demand[], long long gotA[], long long gotB[],
                    long long sorted[], long long &sig) {
    int answer, binaryComps, linearComps;
    sig = 0;
    addToSignature(sig, V);
    addArrayToSignature(sig, n, gotA);
    addArrayToSignature(sig, n, gotB);
    addMeasuresToSignature(sig, n, demand, gotA);
    addMeasuresToSignature(sig, n, demand, gotB);
    for (int k = 0; k < 3; k++) {
        long long X = getX(k, V, n);
        binaryCount(n, sorted, X, answer, binaryComps);
        linearCount(n, sorted, X, answer, linearComps);
        addToSignature(sig, X);
        addToSignature(sig, answer);
        addToSignature(sig, binaryComps);
        addToSignature(sig, linearComps);
    }
}

// Prints the Policy A serving order and the table of litres under A, B and C.
void printSharingTable(int n, int order[], long long demand[], long long gotA[],
                       long long gotB[], long long gotC[]) {
    cout << "Policy A serving order:";
    for (int p = 0; p < n; p++)
        cout << " " << order[p] + 1;
    cout << endl;
    cout << " No    Demand   PolicyA   PolicyB   PolicyC" << endl;
    for (int i = 0; i < n; i++)
        cout << setw(3) << i + 1 << setw(10) << demand[i] << setw(10) << gotA[i]
             << setw(10) << gotB[i] << setw(10) << gotC[i] << endl;
}

// Prints the four measures of one policy, with its letter.
void printMeasureLine(char name, int n, long long demand[], long long got[]) {
    int full, zero;
    long long minPercent, avgPercent;
    measures(n, demand, got, full, zero, minPercent, avgPercent);
    cout << "Policy " << name << ": FULL=" << full << " ZERO=" << zero
         << " MIN%=" << minPercent << " AVG%=" << avgPercent << endl;
}

// Prints the answer and both comparison counts for X1, X2 and X3.
void printSearches(int n, long long sorted[], long long V) {
    int answer, binaryComps, linearComps;
    for (int k = 0; k < 3; k++) {
        long long X = getX(k, V, n);
        binaryCount(n, sorted, X, answer, binaryComps);
        linearCount(n, sorted, X, answer, linearComps);
        cout << "X" << k + 1 << "=" << X << ": answer " << answer << ", binary "
             << binaryComps << " comparisons, linear " << linearComps << " comparisons" << endl;
    }
}

// Part 2: shares the water three ways. Prints only when show is 1.
void runPart2(int id, int par[], int show, long long &sig) {
    int n = par[P_N], order[MAX_MOH];
    long long people[MAX_MOH][NUM_FIELDS], demand[MAX_MOH], sorted[MAX_MOH];
    long long gotA[MAX_MOH], gotB[MAX_MOH], gotC[MAX_MOH], D, V;

    makePeople(id, n, people);
    getDemands(n, people, demand);
    totalDemand(n, people, D);
    V = D * par[P_PCT] / 100;
    makeServingOrder(n, people, par[P_VAR], order);
    policyA(n, demand, order, V, gotA);
    policyB(n, demand, D, V, gotB);
    policyC(n, demand, V, gotC);
    makeSortedDemands(n, demand, sorted);
    part2Signature(n, V, demand, gotA, gotB, sorted, sig);
    if (show == 1) {
        cout << "V = " << V << endl;
        printSharingTable(n, order, demand, gotA, gotB, gotC);
        printMeasureLine('A', n, demand, gotA);
        printMeasureLine('B', n, demand, gotB);
        printMeasureLine('C', n, demand, gotC);
        printSearches(n, sorted, V);
        cout << "P2 SIGNATURE = " << sig << endl;
    }
}

// Draws the M requests: for each request first its litres, then its priority.
void makeRequests(int id, int m, long long litres[], long long priority[]) {
    long long state;
    startPart(state, id, 3);
    for (int j = 0; j < m; j++) {
        litres[j] = rnd(state, 10, 90) * 100;
        priority[j] = rnd(state, 1, 9);
    }
}

// Adds up the priorities of the requests from number j to the last one.
long long priorityLeft(int j, int m, long long priority[]) {
    long long total = 0;
    for (int i = j; i < m; i++)
        total = total + priority[i];
    return total;
}

// Keeps the finished group as the best one if it fits in the tanker and is strictly better.
void checkGroup(int m, long long usedLitres, long long usedPriority, long long Q,
                int taken[], int best[], long long search[]) {
    if (usedLitres > Q)
        return;
    if (usedPriority > search[S_PRIORITY] ||
        (usedPriority == search[S_PRIORITY] && usedLitres < search[S_LITRES])) {
        search[S_PRIORITY] = usedPriority;
        search[S_LITRES] = usedLitres;
        for (int i = 0; i < m; i++)
            best[i] = taken[i];
    }
}

// Recursive search: first TAKE, then SKIP request j (version 1, 2 or 3).
void tankerSearch(int version, int j, int m, long long litres[], long long priority[],
                  long long Q, long long usedLitres, long long usedPriority,
                  int taken[], int best[], long long search[]) {
    search[S_CALLS]++;
    if (version == 3 && usedPriority + priorityLeft(j, m, priority) < search[S_PRIORITY])
        return;
    if (j == m) {
        checkGroup(m, usedLitres, usedPriority, Q, taken, best, search);
        return;
    }
    if (version == 1 || usedLitres + litres[j] <= Q) {
        taken[j] = 1;
        tankerSearch(version, j + 1, m, litres, priority, Q, usedLitres + litres[j],
                     usedPriority + priority[j], taken, best, search);
    }
    taken[j] = 0;
    tankerSearch(version, j + 1, m, litres, priority, Q, usedLitres, usedPriority,
                 taken, best, search);
}

// Runs one version on the first m requests; gives back the best group and its numbers.
void runVersion(int version, int m, long long litres[], long long priority[], long long Q,
                int best[], long long search[]) {
    int taken[MAX_REQ];
    search[S_PRIORITY] = 0;
    search[S_LITRES] = 0;
    search[S_CALLS] = 0;
    for (int i = 0; i < m; i++) {
        taken[i] = 0;
        best[i] = 0;
    }
    tankerSearch(version, 0, m, litres, priority, Q, 0, 0, taken, best, search);
}

// Says 1 if the two groups contain exactly the same requests, otherwise 0.
int sameGroup(int m, int a[], int b[]) {
    for (int i = 0; i < m; i++)
        if (a[i] != b[i])
            return 0;
    return 1;
}

// Adds the request numbers of a group (small to large) to the signature.
void addGroupToSignature(long long &sig, int m, int group[]) {
    for (int j = 0; j < m; j++)
        if (group[j] == 1)
            addToSignature(sig, j + 1);
}

// Prints the request numbers of a group.
void printGroup(int m, int group[]) {
    for (int j = 0; j < m; j++)
        if (group[j] == 1)
            cout << " " << j + 1;
}

// Prints the table of requests.
void printRequests(int m, long long litres[], long long priority[]) {
    cout << "Request  Litres  Priority" << endl;
    for (int j = 0; j < m; j++)
        cout << setw(5) << j + 1 << setw(9) << litres[j] << setw(8) << priority[j] << endl;
}

// Part 3: runs the three versions and the small test. Prints only when show is 1.
void runPart3(int id, int par[], int show, long long &sig) {
    int m = par[P_M], best1[MAX_REQ], best2[MAX_REQ], best3[MAX_REQ], best4[MAX_REQ];
    long long litres[MAX_REQ], priority[MAX_REQ], Q = par[P_Q], Q4;
    long long s1[3], s2[3], s3[3], s4[3];

    makeRequests(id, m, litres, priority);
    runVersion(1, m, litres, priority, Q, best1, s1);
    runVersion(2, m, litres, priority, Q, best2, s2);
    runVersion(3, m, litres, priority, Q, best3, s3);
    Q4 = (litres[0] + litres[1] + litres[2] + litres[3]) / 2;
    runVersion(2, 4, litres, priority, Q4, best4, s4);

    sig = 0;
    for (int j = 0; j < m; j++) {
        addToSignature(sig, litres[j]);
        addToSignature(sig, priority[j]);
    }
    addGroupToSignature(sig, m, best1);
    addToSignature(sig, s1[S_PRIORITY]);
    addToSignature(sig, s1[S_LITRES]);
    addToSignature(sig, s1[S_CALLS]);
    addToSignature(sig, s2[S_CALLS]);
    addToSignature(sig, s3[S_CALLS]);
    addToSignature(sig, Q4);
    addGroupToSignature(sig, 4, best4);
    addToSignature(sig, s4[S_PRIORITY]);
    addToSignature(sig, s4[S_LITRES]);
    addToSignature(sig, s4[S_CALLS]);

    if (show == 1) {
        cout << "Tanker capacity Q = " << Q << " litres, " << m << " requests" << endl;
        printRequests(m, litres, priority);
        cout << "Best group:";
        printGroup(m, best1);
        cout << "  litres " << s1[S_LITRES] << ", priority " << s1[S_PRIORITY] << endl;
        cout << "Calls: Version 1 = " << s1[S_CALLS] << ", Version 2 = " << s2[S_CALLS]
             << ", Version 3 = " << s3[S_CALLS] << endl;
        if (sameGroup(m, best1, best2) == 1 && sameGroup(m, best1, best3) == 1)
            cout << "SAME ANSWER IN ALL VERSIONS: YES." << endl;
        else
            cout << "SAME ANSWER IN ALL VERSIONS: NO." << endl;
        cout << "Small test (Q4 = " << Q4 << ", requests 1 to 4, Version 2): group";
        printGroup(4, best4);
        cout << ", litres " << s4[S_LITRES] << ", priority " << s4[S_PRIORITY]
             << ", calls " << s4[S_CALLS] << endl;
        cout << "P3 SIGNATURE = " << sig << endl;
    }
}

// Sets every cell of a grid to the same value.
void fillGrid(int rows, int cols, int grid[][MAX_COLS], int value) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            grid[i][j] = value;
}

// Step 1: raw heights, row by row, each a random number from 0 to 499.
void makeHeights(long long &state, int rows, int cols, int height[][MAX_COLS]) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            height[i][j] = rnd(state, 0, 499);
}

// Adds a cell and its neighbours inside the map; gives back the sum and the count.
void sumWithNeighbours(int r, int c, int rows, int cols, int height[][MAX_COLS],
                       int &sum, int &count) {
    sum = height[r][c];
    count = 1;
    if (r > 0) {
        sum = sum + height[r - 1][c];
        count++;
    }
    if (r < rows - 1) {
        sum = sum + height[r + 1][c];
        count++;
    }
    if (c > 0) {
        sum = sum + height[r][c - 1];
        count++;
    }
    if (c < cols - 1) {
        sum = sum + height[r][c + 1];
        count++;
    }
}

// One smoothing round, using a second array so new values come from old values only.
void smoothOnce(int rows, int cols, int height[][MAX_COLS]) {
    int newHeight[MAX_ROWS][MAX_COLS], sum, count;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            sumWithNeighbours(i, j, rows, cols, height, sum, count);
            newHeight[i][j] = sum / count;
        }
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            height[i][j] = newHeight[i][j];
}

// Step 3: picks the valley centre and adds 12 for every step a cell is away from it.
void addValley(long long &state, int rows, int cols, int height[][MAX_COLS]) {
    int centreRow = rnd(state, 0, rows - 1);
    int centreCol = rnd(state, 0, cols - 1);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            height[i][j] = height[i][j] + 12 * (absolute(i - centreRow) + absolute(j - centreCol));
}

// Steps 4 and 5: puts "howMany" marks (wells or rocks) on cells that are still empty.
void placeMarks(long long &state, int rows, int cols, int kind[][MAX_COLS], int howMany, int mark) {
    int r, c;
    for (int k = 0; k < howMany; k++) {
        do {
            r = rnd(state, 0, rows - 1);
            c = rnd(state, 0, cols - 1);
        } while (kind[r][c] != CELL_NORMAL);
        kind[r][c] = mark;
    }
}

// Step 6: the storm; fills the rain (mm) of every cell, 0 on rocks.
void makeRain(long long &state, int rows, int cols, int kind[][MAX_COLS], int rain[][MAX_COLS]) {
    int stormRow = rnd(state, 0, rows - 1);
    int stormCol = rnd(state, 0, cols - 1);
    int P = rnd(state, 60, 120);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            rain[i][j] = P - 6 * (absolute(i - stormRow) + absolute(j - stormCol));
            if (rain[i][j] < 0 || kind[i][j] == CELL_ROCK)
                rain[i][j] = 0;
        }
}

// Builds the whole map from the ID: heights, wells, rocks and rain (steps 1 to 6).
void makeMap(int id, int par[], int height[][MAX_COLS], int kind[][MAX_COLS],
             int rain[][MAX_COLS]) {
    int rows = par[P_R], cols = par[P_C];
    long long state;
    startPart(state, id, 4);
    makeHeights(state, rows, cols, height);
    for (int k = 0; k < par[P_SM]; k++)
        smoothOnce(rows, cols, height);
    addValley(state, rows, cols, height);
    fillGrid(rows, cols, kind, CELL_NORMAL);
    placeMarks(state, rows, cols, kind, par[P_KW], CELL_WELL);
    placeMarks(state, rows, cols, kind, par[P_KB], CELL_ROCK);
    makeRain(state, rows, cols, kind, rain);
}

// Row change when moving in direction N, E, S or W.
int rowStep(char letter) {
    if (letter == 'N')
        return -1;
    if (letter == 'S')
        return 1;
    return 0;
}

// Column change when moving in direction N, E, S or W.
int colStep(char letter) {
    if (letter == 'E')
        return 1;
    if (letter == 'W')
        return -1;
    return 0;
}

// Finds the strictly lowest non-rock neighbour (first in direction order on ties); gives 1 or 0.
int findLowerNeighbour(int r, int c, int rows, int cols, int height[][MAX_COLS],
                       int kind[][MAX_COLS], int dir, int &nextRow, int &nextCol) {
    int lowest = height[r][c], found = 0;
    for (int k = 0; k < 4; k++) {
        char letter = DIR_ORDER[dir][k];
        int rr = r + rowStep(letter);
        int cc = c + colStep(letter);
        if (rr >= 0 && rr < rows && cc >= 0 && cc < cols) {
            if (kind[rr][cc] != CELL_ROCK && height[rr][cc] < lowest) {
                lowest = height[rr][cc];
                nextRow = rr;
                nextCol = cc;
                found = 1;
            }
        }
    }
    return found;
}

// Recursive sink search with memory; counts every call.
void findSinkMemo(int r, int c, int rows, int cols, int height[][MAX_COLS], int kind[][MAX_COLS],
                  int dir, int sinkRow[][MAX_COLS], int sinkCol[][MAX_COLS], long long &calls,
                  int &answerRow, int &answerCol) {
    int nextRow, nextCol;
    calls++;
    if (sinkRow[r][c] != -1) {
        answerRow = sinkRow[r][c];
        answerCol = sinkCol[r][c];
    } else {
        if (kind[r][c] == CELL_WELL ||
            findLowerNeighbour(r, c, rows, cols, height, kind, dir, nextRow, nextCol) == 0) {
            answerRow = r;
            answerCol = c;
        } else
            findSinkMemo(nextRow, nextCol, rows, cols, height, kind, dir, sinkRow, sinkCol,
                         calls, answerRow, answerCol);
        sinkRow[r][c] = answerRow;
        sinkCol[r][c] = answerCol;
    }
}

// Recursive sink search WITHOUT memory: always walks all the way down again.
void findSinkPlain(int r, int c, int rows, int cols, int height[][MAX_COLS], int kind[][MAX_COLS],
                   int dir, long long &calls, int &answerRow, int &answerCol) {
    int nextRow, nextCol;
    calls++;
    if (kind[r][c] == CELL_WELL ||
        findLowerNeighbour(r, c, rows, cols, height, kind, dir, nextRow, nextCol) == 0) {
        answerRow = r;
        answerCol = c;
    } else
        findSinkPlain(nextRow, nextCol, rows, cols, height, kind, dir, calls, answerRow, answerCol);
}

// Finds the sink of every non-rock cell, both ways, and counts the calls of each way.
void computeSinks(int rows, int cols, int dir, int height[][MAX_COLS], int kind[][MAX_COLS],
                  int sinkRow[][MAX_COLS], int sinkCol[][MAX_COLS],
                  long long &callsMemo, long long &callsPlain) {
    int a, b;
    fillGrid(rows, cols, sinkRow, -1);
    fillGrid(rows, cols, sinkCol, -1);
    callsMemo = 0;
    callsPlain = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (kind[i][j] != CELL_ROCK) {
                findSinkMemo(i, j, rows, cols, height, kind, dir, sinkRow, sinkCol, callsMemo, a, b);
                findSinkPlain(i, j, rows, cols, height, kind, dir, callsPlain, a, b);
            }
}

// Lists all sinks (cells that are their own sink). Returns how many there are.
int collectSinks(int rows, int cols, int kind[][MAX_COLS], int sinkRow[][MAX_COLS],
                 int sinkCol[][MAX_COLS], int listRow[], int listCol[]) {
    int count = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (kind[i][j] != CELL_ROCK && sinkRow[i][j] == i && sinkCol[i][j] == j) {
                listRow[count] = i;
                listCol[count] = j;
                count++;
            }
    return count;
}

// Puts the sinks in basin order: lower sinks first; same height: smaller row, then column.
void sortSinks(int count, int listRow[], int listCol[], int height[][MAX_COLS]) {
    long long key[MAX_BASINS];
    int order[MAX_BASINS], newRow[MAX_BASINS], newCol[MAX_BASINS];
    for (int k = 0; k < count; k++)
        key[k] = (long long)height[listRow[k]][listCol[k]] * 10000 + listRow[k] * 100 + listCol[k];
    sortIndices(count, key, order);
    for (int k = 0; k < count; k++) {
        newRow[k] = listRow[order[k]];
        newCol[k] = listCol[order[k]];
    }
    for (int k = 0; k < count; k++) {
        listRow[k] = newRow[k];
        listCol[k] = newCol[k];
    }
}

// The name of basin number k: A to Z, then a to z. -1 (a rock) is written as #.
char basinLetter(int k) {
    if (k < 0)
        return '#';
    if (k < 26)
        return 'A' + k;
    if (k < 52)
        return 'a' + (k - 26);
    return '?';
}

// Gives every cell its basin number and fills the basin table (cells and water).
void assignBasins(int rows, int cols, int height[][MAX_COLS], int kind[][MAX_COLS],
                  int rain[][MAX_COLS], int sinkRow[][MAX_COLS], int sinkCol[][MAX_COLS],
                  int listRow[], int listCol[], int count, int basin[][MAX_COLS],
                  long long table[][NUM_BFIELDS]) {
    int basinOfSink[MAX_ROWS][MAX_COLS];
    fillGrid(rows, cols, basinOfSink, -1);
    for (int k = 0; k < count; k++) {
        basinOfSink[listRow[k]][listCol[k]] = k;
        table[k][B_ROW] = listRow[k];
        table[k][B_COL] = listCol[k];
        table[k][B_HEIGHT] = height[listRow[k]][listCol[k]];
        table[k][B_IS_WELL] = 0;
        if (kind[listRow[k]][listCol[k]] == CELL_WELL)
            table[k][B_IS_WELL] = 1;
        table[k][B_CELLS] = 0;
        table[k][B_WATER] = 0;
    }
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            basin[i][j] = -1;
            if (kind[i][j] != CELL_ROCK) {
                int k = basinOfSink[sinkRow[i][j]][sinkCol[i][j]];
                basin[i][j] = k;
                table[k][B_CELLS]++;
                table[k][B_WATER] = table[k][B_WATER] + rain[i][j] * 200;
            }
        }
}

// Does the whole analysis of a map: sinks, basins, the basin table and both call counts.
void analyseMap(int rows, int cols, int dir, int height[][MAX_COLS], int kind[][MAX_COLS],
                int rain[][MAX_COLS], int basin[][MAX_COLS], long long table[][NUM_BFIELDS],
                int &count, long long &callsMemo, long long &callsPlain) {
    int sinkRow[MAX_ROWS][MAX_COLS], sinkCol[MAX_ROWS][MAX_COLS];
    int listRow[MAX_BASINS], listCol[MAX_BASINS];
    computeSinks(rows, cols, dir, height, kind, sinkRow, sinkCol, callsMemo, callsPlain);
    count = collectSinks(rows, cols, kind, sinkRow, sinkCol, listRow, listCol);
    sortSinks(count, listRow, listCol, height);
    assignBasins(rows, cols, height, kind, rain, sinkRow, sinkCol, listRow, listCol, count,
                 basin, table);
}

// Makes the map for an ID (steps 1 to 6) and analyses it. Used by Part 4 and Part 6.
void buildValley(int id, int par[], int height[][MAX_COLS], int kind[][MAX_COLS],
                 int rain[][MAX_COLS], int basin[][MAX_COLS], long long table[][NUM_BFIELDS],
                 int &count, long long &callsMemo, long long &callsPlain) {
    makeMap(id, par, height, kind, rain);
    analyseMap(par[P_R], par[P_C], par[P_DIR], height, kind, rain, basin, table, count,
               callsMemo, callsPlain);
}

// Part 4 signature: all heights, then all basin letters, then the table, then the calls.
void part4Signature(int rows, int cols, int height[][MAX_COLS], int basin[][MAX_COLS],
                    int count, long long table[][NUM_BFIELDS], long long callsMemo,
                    long long callsPlain, long long &sig) {
    sig = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            addToSignature(sig, height[i][j]);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            addToSignature(sig, basinLetter(basin[i][j]));
    for (int k = 0; k < count; k++) {
        addToSignature(sig, table[k][B_ROW]);
        addToSignature(sig, table[k][B_COL]);
        addToSignature(sig, table[k][B_CELLS]);
        addToSignature(sig, table[k][B_WATER]);
    }
    addToSignature(sig, callsMemo);
    addToSignature(sig, callsPlain);
}

// Prints the heights of the map, row by row.
void printHeightMap(int rows, int cols, int height[][MAX_COLS]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            cout << setw(5) << height[i][j];
        cout << endl;
    }
}

// The symbol of a cell in the flow map: # rock, W well, o sink, or an arrow ^ > v <.
char flowSymbol(int r, int c, int rows, int cols, int height[][MAX_COLS], int kind[][MAX_COLS],
                int dir) {
    int nextRow, nextCol;
    if (kind[r][c] == CELL_ROCK)
        return '#';
    if (kind[r][c] == CELL_WELL)
        return 'W';
    if (findLowerNeighbour(r, c, rows, cols, height, kind, dir, nextRow, nextCol) == 0)
        return 'o';
    if (nextRow < r)
        return '^';
    if (nextRow > r)
        return 'v';
    if (nextCol > c)
        return '>';
    return '<';
}

// Prints the flow map and then the basin map.
void printFlowAndBasins(int rows, int cols, int dir, int height[][MAX_COLS], int kind[][MAX_COLS],
                        int basin[][MAX_COLS]) {
    cout << "Flow map:" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            cout << ' ' << flowSymbol(i, j, rows, cols, height, kind, dir);
        cout << endl;
    }
    cout << "Basin map:" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            cout << ' ' << basinLetter(basin[i][j]);
        cout << endl;
    }
}

// Prints the basin table and the number of calls with and without memory.
void printBasinTable(int count, long long table[][NUM_BFIELDS], long long callsMemo,
                     long long callsPlain) {
    cout << "Basin  Sink(r,c)  Height  Kind     Cells  Water(litres)" << endl;
    for (int k = 0; k < count; k++) {
        cout << setw(3) << basinLetter(k) << setw(6) << table[k][B_ROW] << "," << table[k][B_COL]
             << setw(9) << table[k][B_HEIGHT] << "  ";
        if (table[k][B_IS_WELL] == 1)
            cout << "WELL   ";
        else
            cout << "NATURAL";
        cout << setw(7) << table[k][B_CELLS] << setw(14) << table[k][B_WATER] << endl;
    }
    cout << "Calls with memory: " << callsMemo << ", without memory: " << callsPlain << endl;
}

// Part 4: builds and analyses the map. Prints only when show is 1.
void runPart4(int id, int par[], int show, long long &sig) {
    int rows = par[P_R], cols = par[P_C], count;
    int height[MAX_ROWS][MAX_COLS], kind[MAX_ROWS][MAX_COLS];
    int rain[MAX_ROWS][MAX_COLS], basin[MAX_ROWS][MAX_COLS];
    long long table[MAX_BASINS][NUM_BFIELDS], callsMemo, callsPlain;

    buildValley(id, par, height, kind, rain, basin, table, count, callsMemo, callsPlain);
    part4Signature(rows, cols, height, basin, count, table, callsMemo, callsPlain, sig);
    if (show == 1) {
        cout << "Height map:" << endl;
        printHeightMap(rows, cols, height);
        printFlowAndBasins(rows, cols, par[P_DIR], height, kind, basin);
        printBasinTable(count, table, callsMemo, callsPlain);
        cout << "P4 SIGNATURE = " << sig << endl;
    }
}

// Sets the first n x n entries of a matrix to 0.
void clearMatrix(int n, long long m[][MAX_RES]) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            m[i][j] = 0;
}

// Copies an n x n matrix.
void copyMatrix(int n, long long from[][MAX_RES], long long to[][MAX_RES]) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            to[i][j] = from[i][j];
}

// Builds the pipe matrix A from the random numbers of Part 5.
void makePipes(int id, int nr, long long A[][MAX_RES]) {
    long long state;
    clearMatrix(nr, A);
    startPart(state, id, 5);
    for (int u = 0; u < nr; u++)
        for (int v = u + 1; v < nr; v++)
            if (rnd(state, 1, 100) <= 40) {
                A[u][v] = 1;
                A[v][u] = 1;
            }
    for (int v = 1; v < nr; v++) {
        int hasPipe = 0;
        for (int u = 0; u < v; u++)
            if (A[v][u] == 1)
                hasPipe = 1;
        if (hasPipe == 0) {
            A[v][v - 1] = 1;
            A[v - 1][v] = 1;
        }
    }
}

// Lists the pipes (first letter, then second letter). Returns how many pipes there are.
int listPipes(int nr, long long A[][MAX_RES], int pipeFrom[], int pipeTo[]) {
    int count = 0;
    for (int u = 0; u < nr; u++)
        for (int v = u + 1; v < nr; v++)
            if (A[u][v] == 1) {
                pipeFrom[count] = u;
                pipeTo[count] = v;
                count++;
            }
    return count;
}

// Multiplies two n x n matrices into z, keeping remainders modulo 1000003.
void multiply(int n, long long x[][MAX_RES], long long y[][MAX_RES], long long z[][MAX_RES]) {
    long long temp[MAX_RES][MAX_RES];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            long long sum = 0;
            for (int k = 0; k < n; k++)
                sum = (sum + x[i][k] * y[k][j] % WALK_MOD) % WALK_MOD;
            temp[i][j] = sum;
        }
    copyMatrix(n, temp, z);
}

// Method 1: W = A, then K-1 times W = W x A. Counts the multiplications.
void powerByLoop(int n, long long A[][MAX_RES], int K, long long W[][MAX_RES], long long &mults) {
    copyMatrix(n, A, W);
    mults = 0;
    for (int i = 1; i < K; i++) {
        multiply(n, W, A, W);
        mults++;
    }
}

// Method 2 (recursive): power of A by halving k; counts the multiplications.
void powerByRecursion(int n, long long A[][MAX_RES], int k, long long P[][MAX_RES], long long &mults) {
    long long H[MAX_RES][MAX_RES];
    if (k == 1) {
        copyMatrix(n, A, P);
        return;
    }
    powerByRecursion(n, A, k / 2, H, mults);
    multiply(n, H, H, P);
    mults++;
    if (k % 2 == 1) {
        multiply(n, P, A, P);
        mults++;
    }
}

// Makes the matrix L used by the determinant method.
void makeL(int nr, long long A[][MAX_RES], long long L[][MAX_RES]) {
    for (int i = 0; i < nr; i++) {
        L[i][i] = 0;
        for (int j = 0; j < nr; j++)
            if (i != j) {
                L[i][j] = -A[i][j];
                L[i][i] = L[i][i] + A[i][j];
            }
    }
}

// Makes the smaller matrix of an s x s matrix by removing row 0 and column "col".
void makeMinor(long long m[][MAX_RES], int s, int col, long long smaller[][MAX_RES]) {
    for (int i = 1; i < s; i++) {
        int newCol = 0;
        for (int j = 0; j < s; j++)
            if (j != col) {
                smaller[i - 1][newCol] = m[i][j];
                newCol++;
            }
    }
}

// Recursive determinant; counts every call.
long long det(long long m[][MAX_RES], int s, long long &calls) {
    long long smaller[MAX_RES][MAX_RES], total = 0;
    calls++;
    if (s == 1)
        return m[0][0];
    for (int col = 0; col < s; col++) {
        makeMinor(m, s, col, smaller);
        long long part = m[0][col] * det(smaller, s - 1, calls);
        if (col % 2 == 0)
            total = total + part;
        else
            total = total - part;
    }
    return total;
}

// Recursive visit: marks every reservoir that can be reached from u by the group's pipes.
void visit(int u, int n, int group[][MAX_RES], int seen[]) {
    seen[u] = 1;
    for (int v = 0; v < n; v++)
        if (group[u][v] == 1 && seen[v] == 0)
            visit(v, n, group, seen);
}

// Says 1 if the chosen pipes (their numbers are in chosen[]) join all reservoirs.
int groupIsPlan(int nr, int pipeFrom[], int pipeTo[], int chosen[], int need) {
    int group[MAX_RES][MAX_RES], seen[MAX_RES];
    for (int i = 0; i < nr; i++) {
        seen[i] = 0;
        for (int j = 0; j < nr; j++)
            group[i][j] = 0;
    }
    for (int k = 0; k < need; k++) {
        group[pipeFrom[chosen[k]]][pipeTo[chosen[k]]] = 1;
        group[pipeTo[chosen[k]]][pipeFrom[chosen[k]]] = 1;
    }
    visit(0, nr, group, seen);
    for (int i = 0; i < nr; i++)
        if (seen[i] == 0)
            return 0;
    return 1;
}

// Method 2 (recursive): tries every group of pipes; counts groups checked and plans found.
void chooseGroups(int start, int picked, int need, int pipes, int nr, int pipeFrom[],
                  int pipeTo[], int chosen[], long long &groups, long long &plans) {
    if (picked == need) {
        groups++;
        if (groupIsPlan(nr, pipeFrom, pipeTo, chosen, need) == 1)
            plans++;
    } else {
        for (int i = start; i <= pipes - (need - picked); i++) {
            chosen[picked] = i;
            chooseGroups(i + 1, picked + 1, need, pipes, nr, pipeFrom, pipeTo, chosen,
                         groups, plans);
        }
    }
}

// Counts the pipe plans in both ways (four answers by reference).
void countPlans(int nr, long long A[][MAX_RES], int pipes, int pipeFrom[], int pipeTo[],
                long long &plansDet, long long &detCalls, long long &groups, long long &plansGroups) {
    long long L[MAX_RES][MAX_RES];
    int chosen[MAX_PIPES];
    makeL(nr, A, L);
    detCalls = 0;
    plansDet = det(L, nr - 1, detCalls);
    groups = 0;
    plansGroups = 0;
    chooseGroups(0, 0, nr - 1, pipes, nr, pipeFrom, pipeTo, chosen, groups, plansGroups);
}

// Gives the diagonal of A x A (which is the number of pipes at each reservoir).
void squareDiagonal(int nr, long long A[][MAX_RES], long long diagonal[]) {
    long long square[MAX_RES][MAX_RES];
    multiply(nr, A, A, square);
    for (int i = 0; i < nr; i++)
        diagonal[i] = square[i][i];
}

// Part 5 signature in the order the assignment gives.
void part5Signature(int nr, int pipes, int pipeFrom[], int pipeTo[], long long W[][MAX_RES],
                    long long mults1, long long mults2, long long plansDet, long long detCalls,
                    long long groups, long long plansGroups, long long &sig) {
    sig = 0;
    addToSignature(sig, nr);
    addToSignature(sig, pipes);
    for (int k = 0; k < pipes; k++) {
        addToSignature(sig, pipeFrom[k]);
        addToSignature(sig, pipeTo[k]);
    }
    for (int i = 0; i < nr; i++)
        for (int j = 0; j < nr; j++)
            addToSignature(sig, W[i][j]);
    addToSignature(sig, mults1);
    addToSignature(sig, mults2);
    addToSignature(sig, plansDet);
    addToSignature(sig, detCalls);
    addToSignature(sig, groups);
    addToSignature(sig, plansGroups);
}

// Prints the pipe list as letter pairs, for example AB AC BC.
void printPipeList(int pipes, int pipeFrom[], int pipeTo[]) {
    cout << pipes << " pipes:";
    for (int k = 0; k < pipes; k++)
        cout << " " << (char)('A' + pipeFrom[k]) << (char)('A' + pipeTo[k]);
    cout << endl;
}

// Prints an n x n matrix with a title line.
void printMatrix(const char title[], int n, long long m[][MAX_RES]) {
    cout << title << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cout << setw(11) << m[i][j];
        cout << endl;
    }
}

// Prints the plans found by both methods, with the det calls and the groups checked.
void printPlans(long long plansDet, long long detCalls, long long groups, long long plansGroups) {
    cout << "Plans by determinant: " << plansDet << " (det calls " << detCalls << ")" << endl;
    cout << "Plans by trying groups: " << plansGroups << " (groups checked " << groups << ")" << endl;
}

// Part 5: pipes, walks and plans. Prints only when show is 1.
void runPart5(int id, int par[], int show, long long &sig) {
    int nr = par[P_NR], pipes, pipeFrom[MAX_PIPES], pipeTo[MAX_PIPES];
    long long A[MAX_RES][MAX_RES], W1[MAX_RES][MAX_RES], W2[MAX_RES][MAX_RES];
    long long diagonal[MAX_RES], mults1, mults2 = 0;
    long long plansDet, detCalls, groups, plansGroups;

    makePipes(id, nr, A);
    pipes = listPipes(nr, A, pipeFrom, pipeTo);
    powerByLoop(nr, A, par[P_K], W1, mults1);
    powerByRecursion(nr, A, par[P_K], W2, mults2);
    countPlans(nr, A, pipes, pipeFrom, pipeTo, plansDet, detCalls, groups, plansGroups);
    part5Signature(nr, pipes, pipeFrom, pipeTo, W1, mults1, mults2, plansDet, detCalls,
                   groups, plansGroups, sig);
    if (show == 1) {
        printPipeList(pipes, pipeFrom, pipeTo);
        printMatrix("Matrix A:", nr, A);
        squareDiagonal(nr, A, diagonal);
        cout << "Diagonal of A^2:";
        for (int i = 0; i < nr; i++)
            cout << " " << diagonal[i];
        cout << endl;
        printMatrix("Matrix W = A^K (both methods give the same matrix):", nr, W1);
        cout << "Multiplications: Method 1 = " << mults1 << ", Method 2 = " << mults2 << endl;
        printPlans(plansDet, detCalls, groups, plansGroups);
        cout << "P5 SIGNATURE = " << sig << endl;
    }
}

// Writes a whole number (more than 0) in digits into text[] at position pos.
void appendNumber(char text[], int &pos, int number) {
    char digits[12];
    int length = 0;
    while (number > 0) {
        digits[length] = '0' + number % 10;
        length++;
        number = number / 10;
    }
    while (length > 0) {
        length--;
        text[pos] = digits[length];
        pos++;
    }
}

// Writes one row of the basin map in short (run-length) form.
void encodeRow(int row, int cols, int basin[][MAX_COLS], char text[], int &pos) {
    int j = 0;
    while (j < cols) {
        int run = 1;
        while (j + run < cols && basin[row][j + run] == basin[row][j])
            run++;
        if (run > 1)
            appendNumber(text, pos, run);
        text[pos] = basinLetter(basin[row][j]);
        pos++;
        j = j + run;
    }
}

// Builds the report: KAREZ, the 6-digit ID, a colon, then the rows joined by /.
void makeReport(int id, int rows, int cols, int basin[][MAX_COLS], char text[]) {
    char start[6] = {'K', 'A', 'R', 'E', 'Z', '\0'};
    int pos = 0;
    for (int i = 0; start[i] != '\0'; i++) {
        text[pos] = start[i];
        pos++;
    }
    for (int d = 100000; d >= 1; d = d / 10) {
        text[pos] = '0' + id / d % 10;
        pos++;
    }
    text[pos] = ':';
    pos++;
    for (int i = 0; i < rows; i++) {
        if (i > 0) {
            text[pos] = '/';
            pos++;
        }
        encodeRow(i, cols, basin, text, pos);
    }
    text[pos] = '\0';
}

// The hash of the report text: h = (h * 131 + character) % 1000000007 for each character.
void hashText(char text[], long long &hash) {
    hash = 0;
    for (int i = 0; text[i] != '\0'; i++)
        hash = (hash * 131 + text[i]) % 1000000007;
}

// Decodes the report back into a map of characters.
void decodeReport(char text[], int rows, int cols, char decoded[][MAX_COLS]) {
    int pos = 0;
    while (text[pos] != '\0' && text[pos] != ':')
        pos++;
    pos++;
    for (int i = 0; i < rows; i++) {
        int col = 0;
        while (text[pos] != '\0' && text[pos] != '/') {
            int count = 0;
            while (text[pos] >= '0' && text[pos] <= '9') {
                count = count * 10 + (text[pos] - '0');
                pos++;
            }
            if (count == 0)
                count = 1;
            for (int k = 0; k < count && col < cols; k++) {
                decoded[i][col] = text[pos];
                col++;
            }
            pos++;
        }
        if (text[pos] == '/')
            pos++;
    }
}

// Says 1 if decoding the report gives back exactly the basin map, otherwise 0.
int roundTripOk(int rows, int cols, int basin[][MAX_COLS], char text[]) {
    char decoded[MAX_ROWS][MAX_COLS];
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            decoded[i][j] = ' ';
    decodeReport(text, rows, cols, decoded);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (decoded[i][j] != basinLetter(basin[i][j]))
                return 0;
    return 1;
}

// Finds the basin of every mohalla (-1 means cut off by a rock).
void findMohallaBasins(int n, long long people[][NUM_FIELDS], int rows, int cols,
                       int basin[][MAX_COLS], int basinOf[]) {
    for (int i = 0; i < n; i++) {
        int r = people[i][F_ROW] * rows / 100;
        int c = people[i][F_COL] * cols / 100;
        basinOf[i] = basin[r][c];
    }
}

// Shares the water of basin k between its mohallas (full demand or Policy B).
void shareBasin(int k, int n, long long people[][NUM_FIELDS], int basinOf[], long long water,
                long long got[]) {
    long long demand[MAX_MOH], result[MAX_MOH], total = 0;
    int who[MAX_MOH], count = 0;
    for (int i = 0; i < n; i++)
        if (basinOf[i] == k) {
            who[count] = i;
            demand[count] = people[i][F_DEMAND];
            total = total + demand[count];
            count++;
        }
    if (count > 0) {
        if (total <= water) {
            for (int x = 0; x < count; x++)
                result[x] = demand[x];
        } else
            policyB(count, demand, total, water, result);
        for (int x = 0; x < count; x++)
            got[who[x]] = result[x];
    }
}

// Supplies all basins; gives back litres delivered, mohallas cut off and water left.
void supplyWater(int n, long long people[][NUM_FIELDS], int basinOf[], int basins,
                 long long table[][NUM_BFIELDS], long long got[], long long &delivered,
                 int &cutOff, long long &waterLeft) {
    long long totalWater = 0;
    delivered = 0;
    cutOff = 0;
    for (int i = 0; i < n; i++)
        got[i] = 0;
    for (int k = 0; k < basins; k++) {
        shareBasin(k, n, people, basinOf, table[k][B_WATER], got);
        totalWater = totalWater + table[k][B_WATER];
    }
    for (int i = 0; i < n; i++) {
        delivered = delivered + got[i];
        if (basinOf[i] < 0)
            cutOff++;
    }
    waterLeft = totalWater - delivered;
}

// Part 6 signature in the order the assignment gives.
void part6Signature(int n, int basinOf[], long long got[], int length, int smsNeeded,
                    long long hash, long long delivered, long long waterLeft, long long &sig) {
    sig = 0;
    addToSignature(sig, length);
    addToSignature(sig, smsNeeded);
    addToSignature(sig, hash);
    for (int i = 0; i < n; i++) {
        addToSignature(sig, basinLetter(basinOf[i]));
        addToSignature(sig, got[i]);
    }
    addToSignature(sig, delivered);
    addToSignature(sig, waterLeft);
}

// Prints the report data and the supply table.
void printPart6(int n, long long people[][NUM_FIELDS], int basinOf[], long long got[],
                char text[], int length, int smsNeeded, long long hash, int tripOk,
                long long delivered, int cutOff, long long waterLeft) {
    cout << "Report: " << text << endl;
    cout << "Length " << length << ", SMS needed " << smsNeeded << ", hash " << hash << endl;
    if (tripOk == 1)
        cout << "ROUND TRIP: OK" << endl;
    else
        cout << "ROUND TRIP: FAILED" << endl;
    cout << " No  Code    Basin    Demand  Received  Percent" << endl;
    for (int i = 0; i < n; i++)
        cout << setw(3) << i + 1 << "  " << (char)people[i][F_LETTER1] << (char)people[i][F_LETTER2]
             << '-' << people[i][F_NUMBER] << "  " << setw(5) << basinLetter(basinOf[i])
             << setw(10) << people[i][F_DEMAND] << setw(10) << got[i]
             << setw(8) << got[i] * 100 / people[i][F_DEMAND] << endl;
    cout << "Delivered " << delivered << " litres, cut off " << cutOff
         << ", water left " << waterLeft << " litres" << endl;
}

// Part 6: report, SMS data and water supply. Prints only when show is 1.
void runPart6(int id, int par[], int show, long long &sig) {
    int n = par[P_N], count, cutOff, length, smsNeeded, tripOk, basinOf[MAX_MOH];
    int height[MAX_ROWS][MAX_COLS], kind[MAX_ROWS][MAX_COLS];
    int rain[MAX_ROWS][MAX_COLS], basin[MAX_ROWS][MAX_COLS];
    long long people[MAX_MOH][NUM_FIELDS], table[MAX_BASINS][NUM_BFIELDS];
    long long callsMemo, callsPlain, got[MAX_MOH], delivered, waterLeft, hash;
    char text[REPORT_SIZE];

    makePeople(id, n, people);
    buildValley(id, par, height, kind, rain, basin, table, count, callsMemo, callsPlain);
    makeReport(id, par[P_R], par[P_C], basin, text);
    length = textLength(text);
    smsNeeded = (length + 159) / 160;
    hashText(text, hash);
    tripOk = roundTripOk(par[P_R], par[P_C], basin, text);
    findMohallaBasins(n, people, par[P_R], par[P_C], basin, basinOf);
    supplyWater(n, people, basinOf, count, table, got, delivered, cutOff, waterLeft);
    part6Signature(n, basinOf, got, length, smsNeeded, hash, delivered, waterLeft, sig);
    if (show == 1) {
        printPart6(n, people, basinOf, got, text, length, smsNeeded, hash, tripOk,
                   delivered, cutOff, waterLeft);
        cout << "P6 SIGNATURE = " << sig << endl;
    }
}

// Writes the code of mohalla i as text, for example GA-681.
void codeText(long long people[][NUM_FIELDS], int i, char out[]) {
    out[0] = people[i][F_LETTER1];
    out[1] = people[i][F_LETTER2];
    out[2] = '-';
    out[3] = '0' + people[i][F_NUMBER] / 100;
    out[4] = '0' + people[i][F_NUMBER] / 10 % 10;
    out[5] = '0' + people[i][F_NUMBER] % 10;
    out[6] = '\0';
}

// Sorts the mohalla numbers by the text of their codes (insertion sort).
void sortByCode(int n, long long people[][NUM_FIELDS], int order[]) {
    char current[8], other[8];
    int stop;
    for (int i = 0; i < n; i++)
        order[i] = i;
    for (int i = 1; i < n; i++) {
        int key = order[i];
        int j = i - 1;
        codeText(people, key, current);
        stop = 0;
        while (j >= 0 && stop == 0) {
            codeText(people, order[j], other);
            if (textCompare(current, other) < 0) {
                order[j + 1] = order[j];
                j--;
            } else
                stop = 1;
        }
        order[j + 1] = key;
    }
}

// Binary search for a code; gives back the mohalla found (or -1) and the comparisons.
void findByCode(int n, long long people[][NUM_FIELDS], int order[], char key[],
                int &found, int &comparisons) {
    int lo = 0, hi = n - 1;
    char middleCode[8];
    found = -1;
    comparisons = 0;
    while (lo <= hi && found < 0) {
        int mid = (lo + hi) / 2;
        codeText(people, order[mid], middleCode);
        comparisons++;
        int result = textCompare(key, middleCode);
        if (result == 0)
            found = order[mid];
        else if (result < 0)
            hi = mid - 1;
        else
            lo = mid + 1;
    }
}

// Runs part number k (0 to 6): gives back its signature, prints only when show is 1.
void runPartNumber(int k, int id, int par[], int show, long long &sig) {
    switch (k) {
        case 0: runPart0(par, show, sig); break;
        case 1: runPart1(id, par, show, sig); break;
        case 2: runPart2(id, par, show, sig); break;
        case 3: runPart3(id, par, show, sig); break;
        case 4: runPart4(id, par, show, sig); break;
        case 5: runPart5(id, par, show, sig); break;
        default: runPart6(id, par, show, sig); break;
    }
}

// Prints the signatures P0 to P6 and FINAL (made by adding the seven signatures).
void printSignatures(long long sigs[]) {
    long long finalSig = 0;
    for (int k = 0; k < 7; k++) {
        cout << "P" << k << " SIGNATURE = " << sigs[k] << endl;
        addToSignature(finalSig, sigs[k]);
    }
    cout << "FINAL = " << finalSig << endl;
}

// Command ALL: prints Parts 0 to 6 and then all signatures.
void runAll(int id, int par[]) {
    long long sigs[7];
    for (int k = 0; k < 7; k++) {
        cout << "--- Part " << k << " ---" << endl;
        runPartNumber(k, id, par, 1, sigs[k]);
    }
    cout << "--- Signatures ---" << endl;
    printSignatures(sigs);
}

// Command SIGN: works everything out quietly and prints only the signatures.
void runSign(int id, int par[]) {
    long long sigs[7];
    for (int k = 0; k < 7; k++)
        runPartNumber(k, id, par, 0, sigs[k]);
    printSignatures(sigs);
}

// Command FIND code: finds a mohalla by its code with binary search.
void doFind(char words[][LINE_SIZE], int wordCount, int id, int par[]) {
    long long people[MAX_MOH][NUM_FIELDS];
    int order[MAX_MOH], found, comparisons;
    char key[LINE_SIZE];
    if (wordCount < 2) {
        cout << "ERROR: missing value" << endl;
        return;
    }
    makePeople(id, par[P_N], people);
    sortByCode(par[P_N], people, order);
    textCopy(words[1], key);
    toUpper(key);
    findByCode(par[P_N], people, order, key, found, comparisons);
    if (found >= 0)
        cout << "FIND " << words[1] << " finds mohalla " << found + 1 << " with "
             << comparisons << " comparisons." << endl;
    else
        cout << "FIND " << words[1] << " finds no mohalla (" << comparisons
             << " comparisons)." << endl;
}

// Reads the heights for TESTMAP; returns 0 if fine, 1 if missing, 2 if bad.
int readTestHeights(int rows, int cols, int height[][MAX_COLS]) {
    char line[LINE_SIZE], words[MAX_WORDS][LINE_SIZE];
    int status = 0, wordCount, ok;
    long long value;
    for (int i = 0; i < rows; i++) {
        if (readLine(line) == 0) {
            status = 1;
        } else {
            cout << ">> " << line << endl;
            wordCount = splitWords(line, words);
            for (int j = 0; j < cols; j++) {
                if (j >= wordCount) {
                    if (status == 0)
                        status = 1;
                } else {
                    textToNumber(words[j], value, ok);
                    if (ok == 0) {
                        if (status == 0)
                            status = 2;
                    } else
                        height[i][j] = value;
                }
            }
        }
    }
    return status;
}

// Command TESTMAP r c: analyses a small map read from the input.
void doTestMap(char words[][LINE_SIZE], int wordCount, int par[]) {
    int height[MAX_ROWS][MAX_COLS], kind[MAX_ROWS][MAX_COLS];
    int rain[MAX_ROWS][MAX_COLS], basin[MAX_ROWS][MAX_COLS];
    long long table[MAX_BASINS][NUM_BFIELDS], callsMemo, callsPlain, rows, cols;
    int count, ok1, ok2, status;
    if (wordCount < 3) {
        cout << "ERROR: missing value" << endl;
        return;
    }
    textToNumber(words[1], rows, ok1);
    textToNumber(words[2], cols, ok2);
    if (ok1 == 0 || ok2 == 0 || rows < 1 || rows > MAX_ROWS || cols < 1 || cols > MAX_COLS) {
        cout << "ERROR: bad number" << endl;
        return;
    }
    status = readTestHeights(rows, cols, height);
    if (status == 1)
        cout << "ERROR: missing value" << endl;
    else if (status == 2)
        cout << "ERROR: bad number" << endl;
    else {
        fillGrid(rows, cols, kind, CELL_NORMAL);
        fillGrid(rows, cols, rain, 0);
        analyseMap(rows, cols, par[P_DIR], height, kind, rain, basin, table, count,
                   callsMemo, callsPlain);
        cout << "Test map " << rows << " x " << cols << endl;
        printFlowAndBasins(rows, cols, par[P_DIR], height, kind, basin);
        printBasinTable(count, table, callsMemo, callsPlain);
    }
}

// Reads the pipes for TESTPIPES; returns 0 if fine, 1 if missing, 2 if bad.
int readTestPipes(int n, int m, long long A[][MAX_RES]) {
    char line[LINE_SIZE], words[MAX_WORDS][LINE_SIZE];
    int status = 0, wordCount, u, v;
    clearMatrix(n, A);
    for (int k = 0; k < m; k++) {
        if (readLine(line) == 0) {
            status = 1;
        } else {
            cout << ">> " << line << endl;
            wordCount = splitWords(line, words);
            if (wordCount < 2) {
                if (status == 0)
                    status = 1;
            } else {
                toUpper(words[0]);
                toUpper(words[1]);
                u = words[0][0] - 'A';
                v = words[1][0] - 'A';
                if (textLength(words[0]) != 1 || textLength(words[1]) != 1 ||
                    u < 0 || u >= n || v < 0 || v >= n) {
                    if (status == 0)
                        status = 2;
                } else if (u != v) {
                    A[u][v] = 1;
                    A[v][u] = 1;
                }
            }
        }
    }
    return status;
}

// Command TESTPIPES n m: reads your own network and prints its plans in both ways.
void doTestPipes(char words[][LINE_SIZE], int wordCount) {
    long long A[MAX_RES][MAX_RES], n, m, plansDet, detCalls, groups, plansGroups;
    int pipeFrom[MAX_PIPES], pipeTo[MAX_PIPES], pipes, ok1, ok2, status;
    if (wordCount < 3) {
        cout << "ERROR: missing value" << endl;
        return;
    }
    textToNumber(words[1], n, ok1);
    textToNumber(words[2], m, ok2);
    if (ok1 == 0 || ok2 == 0 || n < 2 || n > 8 || m > 100) {
        cout << "ERROR: bad number" << endl;
        return;
    }
    status = readTestPipes(n, m, A);
    if (status == 1)
        cout << "ERROR: missing value" << endl;
    else if (status == 2)
        cout << "ERROR: bad number" << endl;
    else {
        pipes = listPipes(n, A, pipeFrom, pipeTo);
        countPlans(n, A, pipes, pipeFrom, pipeTo, plansDet, detCalls, groups, plansGroups);
        printPipeList(pipes, pipeFrom, pipeTo);
        printPlans(plansDet, detCalls, groups, plansGroups);
    }
}

// Command HELP: lists all the commands.
void printHelp() {
    cout << "ID n             set your ID (0 to 999999) and print Part 0" << endl;
    cout << "PARAMS           print Part 0" << endl;
    cout << "PEOPLE           print Part 1" << endl;
    cout << "SHARE            print Part 2" << endl;
    cout << "TANKER           print Part 3" << endl;
    cout << "MAP              print Part 4" << endl;
    cout << "PIPES            print Part 5" << endl;
    cout << "REPORT           print Part 6" << endl;
    cout << "FIND code        find a mohalla by its code" << endl;
    cout << "TESTMAP r c      test Part 4 on your own map (next r lines)" << endl;
    cout << "TESTPIPES n m    test Part 5 on your own network (next m lines)" << endl;
    cout << "ALL              print Parts 0 to 6, then all signatures" << endl;
    cout << "SIGN             print only the signatures" << endl;
    cout << "HELP             list the commands" << endl;
    cout << "QUIT             stop the program" << endl;
}

// Command ID n: checks the number, stores the ID, works out the parameters, prints Part 0.
void setId(char words[][LINE_SIZE], int wordCount, int &id, int &idIsSet, int par[]) {
    long long value, sig;
    int ok;
    if (wordCount < 2) {
        cout << "ERROR: missing value" << endl;
        return;
    }
    textToNumber(words[1], value, ok);
    if (ok == 0)
        cout << "ERROR: bad number" << endl;
    else if (value > 999999)
        cout << "ERROR: ID must be from 0 to 999999" << endl;
    else {
        id = value;
        idIsSet = 1;
        computeParameters(id, par);
        runPart0(par, 1, sig);
    }
}

// Gives the number of a command word (already in capitals), or 0 if it is not a command.
int commandNumber(const char word[]) {
    for (int k = 1; k <= 15; k++)
        if (textCompare(word, CMD_NAME[k]) == 0)
            return k;
    return 0;
}

// Carries out a command that needs an ID. The action is chosen with a switch.
void doCommand(int command, char words[][LINE_SIZE], int wordCount, int id, int par[]) {
    long long sig;
    switch (command) {
        case CMD_PARAMS: runPart0(par, 1, sig); break;
        case CMD_PEOPLE: runPart1(id, par, 1, sig); break;
        case CMD_SHARE: runPart2(id, par, 1, sig); break;
        case CMD_TANKER: runPart3(id, par, 1, sig); break;
        case CMD_MAP: runPart4(id, par, 1, sig); break;
        case CMD_PIPES: runPart5(id, par, 1, sig); break;
        case CMD_REPORT: runPart6(id, par, 1, sig); break;
        case CMD_FIND: doFind(words, wordCount, id, par); break;
        case CMD_TESTMAP: doTestMap(words, wordCount, par); break;
        case CMD_TESTPIPES: doTestPipes(words, wordCount); break;
        case CMD_ALL: runAll(id, par); break;
        case CMD_SIGN: runSign(id, par); break;
    }
}

// Handles one command line that was cut into words. Returns 0 only for QUIT.
int handleLine(char words[][LINE_SIZE], int wordCount, int &id, int &idIsSet, int par[]) {
    int command;
    toUpper(words[0]);
    command = commandNumber(words[0]);
    if (command == 0)
        cout << "ERROR: unknown command" << endl;
    else if (command == CMD_QUIT)
        return 0;
    else if (command == CMD_HELP)
        printHelp();
    else if (command == CMD_ID)
        setId(words, wordCount, id, idIsSet, par);
    else if (idIsSet == 0)
        cout << "ERROR: give ID first" << endl;
    else
        doCommand(command, words, wordCount, id, par);
    return 1;
}

// Reads and carries out commands until QUIT or the end of the input.
void controlRoom() {
    char line[LINE_SIZE], words[MAX_WORDS][LINE_SIZE];
    int par[NUM_PARAMS], id = 0, idIsSet = 0, wordCount, keepGoing = 1;
    while (keepGoing == 1 && readLine(line) == 1) {
        wordCount = splitWords(line, words);
        if (wordCount > 0) {
            cout << ">> " << line << endl;
            keepGoing = handleLine(words, wordCount, id, idIsSet, par);
        }
    }
}

// The first line printed is the banner; then the control room takes over.
int main() {
    cout << "KAREZ-26 by Noor Jehangir, CMS ID 618794" << endl;
    controlRoom();
    return 0;
}