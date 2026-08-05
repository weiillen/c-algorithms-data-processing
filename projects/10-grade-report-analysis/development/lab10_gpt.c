// EE231000 Lab10. Grade Report
// 112006265, 蔡定宇
// 2025/05/05

#include <stdio.h>

// Department codes: stored as enum constants in static memory
typedef enum { math, phys, chem } DEPT;

// Student record structure stored in global array
// Fields:
//   ID        - unique student identifier (input/output)
//   Fname     - first name string, stored in automatic array via scanf
//   Lname     - last name string, stored similarly
//   dept      - department code (DEPT enum), derived from int input
//   mt1, mt2  - midterm scores (double precision), input and used in calculations
//   final     - final exam score (double precision)
//   total     - weighted total score (double), computed from mt1, mt2, final
//   selected  - flag (int) to mark top students when selecting highest scores
typedef struct student {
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

// Global array to hold all 100 student records in static storage
Student All[100];

// Helper: compute average by dividing sum by constant count (100)
// Input: sum of 100 values
// Output: average (double)
static double average(double sum) {
    return sum / 100.0;
}

// Clear the 'selected' flags for all student records
// Called before selecting top scores for each category
static void clear_selected(void) {
    int i;
    for (i = 0; i < 100; i++) {
        All[i].selected = 0;
    }
}

int main(void) {
    // Buffer to read and discard header line from input data file
    char header[256];          // automatic storage, holds one line
    if (!fgets(header, sizeof header, stdin)) {
        // if reading fails, exit with error code
        return 1;
    }

    // Read 100 student records from standard input
    // Each line: ID, first name, last name, dept code, mt1, mt2, final
    {
        int i;
        for (i = 0; i < 100; i++) {
            int dept_int;      // temp storage for enum conversion
            scanf("%d %19s %19s %d %lf %lf %lf",
                  &All[i].ID,
                  All[i].Fname,    // input buffer writes into automatic char array
                  All[i].Lname,
                  &dept_int,
                  &All[i].mt1,
                  &All[i].mt2,
                  &All[i].final);
            All[i].dept  = (DEPT)dept_int;            // convert int to enum
            // Calculate weighted total: 30% midterm1, 30% midterm2, 40% final
            All[i].total = All[i].mt1 * 0.30
                         + All[i].mt2 * 0.30
                         + All[i].final * 0.40;
            All[i].selected = 0;                      // initialize flag
        }
    }

    // Accumulate sums for averages
    double sum_tot = 0.0;
    double sum_m1  = 0.0;
    double sum_m2  = 0.0;
    double sum_f   = 0.0;
    {
        int i;
        for (i = 0; i < 100; i++) {
            sum_tot += All[i].total;
            sum_m1  += All[i].mt1;
            sum_m2  += All[i].mt2;
            sum_f   += All[i].final;
        }
    }

    // Constant mapping DEPT enum to printable names
    const char *dept_name[] = { "Math", "Phys", "Chem" };

    // Reminder: for equal scores, select the student earlier in the input file (top to bottom) as tie-break
    
    // === Term average & top 3 total scores ===
    // Print term average with 2 decimal places
    printf("Term average: %.2f\n\n", average(sum_tot));
    printf("Top students:\n");
    {
        int k;
        for (k = 0; k < 3; k++) {
            double best = -1.0;  // track highest unselected total
            int idx = -1;        // index of student with best score
            int i;
            for (i = 0; i < 100; i++) {
                if (!All[i].selected && All[i].total > best) {
                    best = All[i].total;
                    idx  = i;
                }
            }
            All[idx].selected = 1;  // mark chosen student
            printf("%.2f: %d %s %s (%s)\n",
                   best,
                   All[idx].ID,
                   All[idx].Fname,
                   All[idx].Lname,
                   dept_name[All[idx].dept]);
        }
    }

    // === Midterm 1 average & top 3 ===
    clear_selected();
    printf("\nMidterm 1 average: %.2f\n", average(sum_m1));
    printf("Top students:\n\n");
    {
        int k;
        for (k = 0; k < 3; k++) {
            double best = -1.0;
            int idx = -1;
            int i;
            for (i = 0; i < 100; i++) {
                if (!All[i].selected && All[i].mt1 > best) {
                    best = All[i].mt1;
                    idx  = i;
                }
            }
            All[idx].selected = 1;
            printf("%.1f: %d %s %s (%s)\n",
                   best,
                   All[idx].ID,
                   All[idx].Fname,
                   All[idx].Lname,
                   dept_name[All[idx].dept]);
        }
    }

    // === Midterm 2 average & top 3 ===
    clear_selected();
    printf("\nMidterm 2 average: %.2f\n", average(sum_m2));
    printf("Top students:\n\n");
    {
        int k;
        for (k = 0; k < 3; k++) {
            double best = -1.0;
            int idx = -1;
            int i;
            for (i = 0; i < 100; i++) {
                if (!All[i].selected && All[i].mt2 > best) {
                    best = All[i].mt2;
                    idx  = i;
                }
            }
            All[idx].selected = 1;
            printf("%.1f: %d %s %s (%s)\n",
                   best,
                   All[idx].ID,
                   All[idx].Fname,
                   All[idx].Lname,
                   dept_name[All[idx].dept]);
        }
    }

    // === Final exam average & top 3 ===
    clear_selected();
    printf("\nFinal average: %.2f\n", average(sum_f));
    printf("Top students:\n\n");
    {
        int k;
        for (k = 0; k < 3; k++) {
            double best = -1.0;
            int idx = -1;
            int i;
            for (i = 0; i < 100; i++) {
                if (!All[i].selected && All[i].final > best) {
                    best = All[i].final;
                    idx  = i;
                }
            }
            All[idx].selected = 1;
            printf("%.1f: %d %s %s (%s)\n",
                   best,
                   All[idx].ID,
                   All[idx].Fname,
                   All[idx].Lname,
                   dept_name[All[idx].dept]);
        }
    }

    return 0;
}
