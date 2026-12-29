/*
 * File: ex12.c
 * ------------
 * Chapter 16, exercise 12.  This program represents a project as a
 * graph in which the nodes are tasks and an arc from one task to
 * another means that the first must be completed before the second
 * can begin.  It reads the description of a project from a file and
 * displays a schedule: for each month in which something happens,
 * the tasks that end, the tasks that start, and the number of
 * people at work from then on.  Every task starts as early as its
 * prerequisites allow.
 *
 * Format of the project file (designed for this exercise).  Each
 * line has one of these forms; the description ends at a blank line
 * or at the end of the file:
 *
 *     name: people, months     a task, the number of employees it
 *                              requires and its duration in months
 *     name1 -> name2           task name1 must be finished before
 *                              task name2 starts
 *     name                     a milestone (see below)
 *
 * A name that appears in a dependency without having a task line of
 * its own is a milestone: a node such as Start or Finish that needs
 * no people and takes no time.  Milestones take part in the ordering
 * but are not shown in the schedule.  The file project.txt describes
 * the software project used as the example in the book.
 *
 * Data blocks.  The data field of each node points to a taskT
 * record with the name, staffing and duration of the task and the
 * months in which it starts and ends once the schedule has been
 * computed.  The data field of the graph is a symbol table that
 * maps task names to nodes.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "symtab.h"
#include "set.h"
#include "foreach.h"
#include "graph.h"

/*
 * Type: stateT
 * ------------
 * The state of a task while the schedule is being computed.
 */

typedef enum { Unscheduled, InProgress, Scheduled } stateT;

/*
 * Type: taskT
 * -----------
 * The data block attached to each node of the project graph.
 */

typedef struct {
    string name;
    int staff;
    int duration;
    int start, finish;
    stateT state;
} taskT;

/* Private function prototypes */

static graphADT ReadProject(FILE *infile);
static nodeADT FindOrCreateTask(graphADT graph, string name);
static void ScanTaskData(string spec, taskT *task);
static void ComputeSchedule(graphADT graph);
static void ScheduleTask(nodeADT node);
static void DisplaySchedule(graphADT graph);
static int NextEventTime(graphADT graph, int after);
static void DisplayTaskList(graphADT graph, string label, int month,
                            bool starting);
static taskT *Task(nodeADT node);
static string TrimmedSubString(string s, int p1, int p2);
static bool IsBlankLine(string line);

/* Main program */

int main(void)
{
    FILE *infile;
    graphADT graph;
    string name;

    while (TRUE) {
        printf("Project file: ");
        name = GetLine();
        if (name == NULL) Error("No project file was specified");
        infile = fopen(name, "r");
        if (infile != NULL) break;
        printf("Cannot open the file %s.  Try again.\n", name);
    }
    graph = ReadProject(infile);
    fclose(infile);
    ComputeSchedule(graph);
    DisplaySchedule(graph);
    return (0);
}

/*
 * Function: ReadProject
 * Usage: graph = ReadProject(infile);
 * -----------------------------------
 * Reads a project description in the format explained at the
 * beginning of this file and returns the corresponding graph.
 */

static graphADT ReadProject(FILE *infile)
{
    graphADT graph;
    nodeADT n1, n2;
    string line;
    int pos, len;

    graph = NewGraph();
    SetGraphData(graph, NewSymbolTable());
    while ((line = ReadLine(infile)) != NULL && !IsBlankLine(line)) {
        len = StringLength(line);
        if ((pos = FindString("->", line, 0)) != -1) {
            n1 = FindOrCreateTask(graph, TrimmedSubString(line, 0, pos - 1));
            n2 = FindOrCreateTask(graph,
                                  TrimmedSubString(line, pos + 2, len - 1));
            Connect(n1, n2);
        } else if ((pos = FindChar(':', line, 0)) != -1) {
            n1 = FindOrCreateTask(graph, TrimmedSubString(line, 0, pos - 1));
            ScanTaskData(line + pos + 1, Task(n1));
        } else {
            (void) FindOrCreateTask(graph, TrimmedSubString(line, 0, len - 1));
        }
        FreeBlock(line);
    }
    if (line != NULL) FreeBlock(line);
    return (graph);
}

/*
 * Function: FindOrCreateTask
 * Usage: node = FindOrCreateTask(graph, name);
 * --------------------------------------------
 * Returns the node for the task with the given name.  If there is
 * none, the function creates the node together with its data block,
 * which describes a milestone until a task line says otherwise.
 */

static nodeADT FindOrCreateTask(graphADT graph, string name)
{
    symtabADT table;
    nodeADT node;
    taskT *task;

    if (StringLength(name) == 0) Error("Missing task name");
    table = GetGraphData(graph);
    node = Lookup(table, name);
    if (node == UNDEFINED) {
        task = New(taskT *);
        task->name = name;
        task->staff = task->duration = 0;
        task->start = task->finish = 0;
        task->state = Unscheduled;
        node = NewNode(graph);
        SetNodeData(node, task);
        Enter(table, name, node);
    }
    return (node);
}

/*
 * Function: ScanTaskData
 * Usage: ScanTaskData(spec, task);
 * --------------------------------
 * Extracts the two numbers of a task line (people and months), which
 * are separated by a comma, from the text that follows the colon.
 */

static void ScanTaskData(string spec, taskT *task)
{
    char extra;

    if (sscanf(spec, " %d , %d %c", &task->staff, &task->duration,
               &extra) != 2 || task->staff < 0 || task->duration < 0) {
        Error("Illegal data for task %s:%s", task->name, spec);
    }
}

/*
 * Function: ComputeSchedule
 * Usage: ComputeSchedule(graph);
 * ------------------------------
 * Fills in the start and finish fields of every task.
 */

static void ComputeSchedule(graphADT graph)
{
    nodeADT node;

    foreach (node in Nodes(graph)) {
        Task(node)->state = Unscheduled;
    }
    foreach (node in Nodes(graph)) {
        ScheduleTask(node);
    }
}

/*
 * Function: ScheduleTask
 * Usage: ScheduleTask(node);
 * --------------------------
 * Computes when the task at the given node starts and ends.  A task
 * starts in the month in which the last of its prerequisites ends,
 * or in month 0 if it has none, so the function first schedules,
 * recursively, the tasks at the start of the arcs that enter the
 * node.  The state field makes sure that each task is scheduled only
 * once, and reveals a circular chain of dependencies: in that case
 * the recursion comes back to a task that is still in progress.
 */

static void ScheduleTask(nodeADT node)
{
    taskT *task, *prerequisite;
    arcADT arc;

    task = Task(node);
    if (task->state == Scheduled) return;
    if (task->state == InProgress) {
        Error("The task %s depends on itself", task->name);
    }
    task->state = InProgress;
    task->start = 0;
    foreach (arc in ArcsTo(node)) {
        ScheduleTask(StartOfArc(arc));
        prerequisite = Task(StartOfArc(arc));
        if (prerequisite->finish > task->start) {
            task->start = prerequisite->finish;
        }
    }
    task->finish = task->start + task->duration;
    task->state = Scheduled;
}

/*
 * Function: DisplaySchedule
 * Usage: DisplaySchedule(graph);
 * ------------------------------
 * Displays the schedule month by month.  Only the months in which
 * a task starts or ends appear.  The staffing level shown for a
 * month counts the tasks that are under way once the events of that
 * month have taken place: those that have started and not ended.
 */

static void DisplaySchedule(graphADT graph)
{
    nodeADT node;
    taskT *task;
    int month, staff;

    month = -1;
    while ((month = NextEventTime(graph, month)) != -1) {
        printf("Month %d:\n", month);
        DisplayTaskList(graph, "End", month, FALSE);
        DisplayTaskList(graph, "Start", month, TRUE);
        staff = 0;
        foreach (node in Nodes(graph)) {
            task = Task(node);
            if (task->start <= month && month < task->finish) {
                staff += task->staff;
            }
        }
        printf("  Staff at end of month: %d\n", staff);
    }
}

/*
 * Function: NextEventTime
 * Usage: month = NextEventTime(graph, after);
 * -------------------------------------------
 * Returns the first month later than after in which a task starts
 * or ends, or -1 if there is none.  Milestones are not considered.
 */

static int NextEventTime(graphADT graph, int after)
{
    nodeADT node;
    taskT *task;
    int result;

    result = -1;
    foreach (node in Nodes(graph)) {
        task = Task(node);
        if (task->duration == 0) continue;
        if (task->start > after && (result == -1 || task->start < result)) {
            result = task->start;
        }
        if (task->finish > after && (result == -1 || task->finish < result)) {
            result = task->finish;
        }
    }
    return (result);
}

/*
 * Function: DisplayTaskList
 * Usage: DisplayTaskList(graph, label, month, starting);
 * ------------------------------------------------------
 * Displays on one line, after the label, the names of the tasks
 * that start in the given month (if starting is TRUE) or that end
 * in it (if starting is FALSE).  Nothing is displayed if there are
 * no such tasks.  The tasks appear in the order of the project file.
 */

static void DisplayTaskList(graphADT graph, string label, int month,
                            bool starting)
{
    nodeADT node;
    taskT *task;
    int count;

    count = 0;
    foreach (node in Nodes(graph)) {
        task = Task(node);
        if (task->duration == 0) continue;
        if ((starting ? task->start : task->finish) == month) {
            if (count == 0) {
                printf("  %s %s", label, task->name);
            } else {
                printf(", %s", task->name);
            }
            count++;
        }
    }
    if (count > 0) printf("\n");
}

/*
 * Function: Task
 * --------------
 * Returns the data block of a node as a pointer to a taskT.
 */

static taskT *Task(nodeADT node)
{
    return ((taskT *) GetNodeData(node));
}

/*
 * Function: TrimmedSubString
 * Usage: name = TrimmedSubString(s, p1, p2);
 * ------------------------------------------
 * Returns a copy of the characters of s between positions p1 and p2
 * inclusive, without the white space at either end.
 */

static string TrimmedSubString(string s, int p1, int p2)
{
    while (p1 <= p2 && isspace((unsigned char) s[p1])) p1++;
    while (p2 >= p1 && isspace((unsigned char) s[p2])) p2--;
    return (SubString(s, p1, p2));
}

/*
 * Function: IsBlankLine
 * ---------------------
 * Returns TRUE if the line contains nothing but white space.
 */

static bool IsBlankLine(string line)
{
    int i;

    for (i = 0; line[i] != '\0'; i++) {
        if (!isspace((unsigned char) line[i])) return (FALSE);
    }
    return (TRUE);
}
