// EE231000 Lab10. Grade Report
// 112006265, 蔡定宇
// 2025/05/05

#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100  /* maximum number of student records */

// DEPT enum constants stored in static memory
// Purpose: represent student department codes
// Values : math=0, phys=1, chem=2
typedef enum { math, phys, chem } DEPT;

// Student struct stored in global array
// Purpose: hold one student's data and tie-break flag
// Fields: ID (int), Fname/Lname (char[20]), dept (DEPT),
//         mt1, mt2, final (double), total (double), selected (int)
typedef struct {
    int     ID;
    char    Fname[20];
    char    Lname[20];
    DEPT    dept;
    double  mt1;
    double  mt2;
    double  final;
    double  total;
    int     selected;
} Student;

// Global array for up to MAX_STUDENTS students
Student All[MAX_STUDENTS];

// Department names lookup table
const char *dept_name[] = { "Math", "Phys", "Chem" };

// Function: Average
// Purpose : Compute arithmetic mean
// Input   : sum (double), total of values; n (int), count of values
// Returns : average (double) or 0.0 if n <= 0
static double Average(double sum, int n)
{
    if (n > 0)
        return sum / n;
    else
        return 0.0;
}

// Function: clearSelected
// Purpose : reset 'selected' flags for first n records
// Input   : n (int), number of student records to clear
static void clearSelected(int n)
{
    int i;
    for (i = 0; i < n; i++)
        All[i].selected = 0;
}

// ScoreFn type: extract a score from a Student
typedef double (*ScoreFn)(const Student *);

// get_total function
// Purpose: return total score from a Student
static double get_total(const Student *s)
{
    return s->total;
}

// get_mt1 function
// Purpose: return midterm1 score
static double get_mt1(const Student *s)
{
    return s->mt1;
}

// get_mt2 function
// Purpose: return midterm2 score
static double get_mt2(const Student *s)
{
    return s->mt2;
}

// get_final function
// Purpose: return final exam score
static double get_final(const Student *s)
{
    return s->final;
}

// Function: selectTop
// Purpose : find and mark highest unselected student
// Input   : scoreOf (ScoreFn), scores extractor;
//           n        (int), number of valid entries;
//           out_best (double*), pointer to store chosen score
// Returns : index of chosen student
static int selectTop(ScoreFn scoreOf, int n, double *out_best)
{
    double best = -1.0;
    int idx = -1;
    int i;

    for (i = 0; i < n; i++) {
        double sc = scoreOf(&All[i]);
        if (!All[i].selected && sc > best) {
            best = sc;
            idx  = i;
        }
    }
    All[idx].selected = 1;
    *out_best = best;
    return idx;
}

// Function: printCategory
// Purpose : print average and top-3 list for a category
// Input   : label  (const char*), category name;
//           scoreOf(ScoreFn), extractor function;
//           sum    (double), sum for average;
//           n      (int), count of students;
//           fmt    (const char*), printf format for score
// Returns : writes to stdout
static void printCategory(const char *label,
                          ScoreFn scoreOf,
                          double sum,
                          int n,
                          const char *fmt)
{
    int k;        // loop counter for top-3 selection
    double best;  // holds best score from selectTop
    int idx;      // holds index of chosen student

    printf("%s average: %.2f\n\n", label, Average(sum, n));
    clearSelected(n);
    printf("Top students:\n");

    for (k = 0; k < 3; k++) {
        idx = selectTop(scoreOf, n, &best);
        printf("    ");             // indent for score lines
        printf(fmt, best);           // print formatted score
        printf(": %d %s %s (%s)\n",  // print student info
               All[idx].ID,
               All[idx].Fname,
               All[idx].Lname,
               dept_name[All[idx].dept]);
    }
    printf("\n");  // blank line after category
}

int main(void)
{
    int ch;               // getchar() return for header skip
    int count;            // number of records read
    char dept_str[10];    // input dept as string
    int i;                // loop index
    double sum_total;     // sum of weighted totals
    double sum_mt1;       // sum of midterm1 scores
    double sum_mt2;       // sum of midterm2 scores
    double sum_final;     // sum of final exam scores

    // Initialization
    count     = 0;
    sum_total = sum_mt1 = sum_mt2 = sum_final = 0.0;

    // Skip header line
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;

    // Read up to MAX_STUDENTS student records
    while (count < MAX_STUDENTS &&
           scanf("%d %19s %19s %9s %lf %lf %lf",
                 &All[count].ID,
                 All[count].Fname,
                 All[count].Lname,
                 dept_str,
                 &All[count].mt1,
                 &All[count].mt2,
                 &All[count].final) == 7) {
        // Map dept_str to enum
        if (strcmp(dept_str, "Math") == 0)
            All[count].dept = math;
        else if (strcmp(dept_str, "Phys") == 0)
            All[count].dept = phys;
        else if (strcmp(dept_str, "Chem") == 0)
            All[count].dept = chem;

        // Compute weighted total
        All[count].total = All[count].mt1 * 0.3
                         + All[count].mt2 * 0.3
                         + All[count].final * 0.4;

        // Accumulate sums
        sum_total += All[count].total;
        sum_mt1   += All[count].mt1;
        sum_mt2   += All[count].mt2;
        sum_final += All[count].final;

        All[count].selected = 0;  // init flag
        count++;
    }

    // Print reports
    printCategory("Term",      get_total, sum_total, count, "%.2f");
    printCategory("Midterm 1", get_mt1,   sum_mt1,   count, "%.1f");
    printCategory("Midterm 2", get_mt2,   sum_mt2,   count, "%.1f");
    printCategory("Final",     get_final, sum_final, count, "%.1f");

    return 0;
}
