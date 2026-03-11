#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Defining the parameters of a task
typedef struct task{
    int id; //Unique identity to identify the task
    char name[100]; //Name of the task
    int priority; //Priority of the task - lower number = higher priority (eg: 1 means highest priority)
    char deadline[100]; //Deadline of the submission/completion of a task
    char category[100]; //Category under which the task falls in (eg: personal or work related task)
    struct task* next; //Address of the task of next priority
} task;
task* head = NULL;


//Inserting the task according to its priority
void insertTask(int id, char name[], int priority, char deadline[], char category[]) {
    task* current = head;

    // Step 1: Shift priorities if needed
    while (current != NULL) {
        if (current->priority >= priority) {
            current->priority += 1;
        }
        current = current->next;
    }

    // Step 2: Create new task
    task* newTask = (task*)malloc(sizeof(task));
    newTask->id = id;
    strcpy(newTask->name, name);
    newTask->priority = priority;
    strcpy(newTask->deadline, deadline);

    size_t len = strlen(category);
    if (len > 0 && category[len - 1] == '\n') {
        category[len - 1] = '\0';
    }
    strcpy(newTask->category, category);

    newTask->next = NULL;

    // Step 3: Insert into sorted list
    if (head == NULL || newTask->priority < head->priority) {
        newTask->next = head;
        head = newTask;
    } else {
        current = head;
        while (current->next != NULL && current->next->priority <= newTask->priority) {
            current = current->next;
        }
        newTask->next = current->next;
        current->next = newTask;
    }

    printf("Task inserted successfully.\n");
}


//Changing priority of a task in the scheduler
void changePriority(int oldPriority, int newPriority) {
    if (head == NULL) {
        printf("No tasks to update.\n");
        return;
    }

    task *prev = NULL, *current = head, *target = NULL;

    // Step 1: Find the task with oldPriority
    while (current != NULL) {
        if (current->priority == oldPriority) {
            target = current;
            break;
        }
        prev = current;
        current = current->next;
    }

    if (target == NULL) {
        printf("No task with priority %d found.\n", oldPriority);
        return;
    }

    // Step 2: Remove the task from the list
    if (prev == NULL) {
        head = target->next;
    } else {
        prev->next = target->next;
    }

    // Step 3: Adjust priorities of other tasks
    task* temp = head;
    if (newPriority < oldPriority) {
        // Moving up the required task: shift other tasks down (increment the chosen task)
        while (temp != NULL) {
            if (temp->priority >= newPriority && temp->priority < oldPriority) {
                temp->priority += 1;
            }
            temp = temp->next;
        }
    } else if (newPriority > oldPriority) {
        // Moving down the required task: shift other tasks up (decrement the chosen task)
        while (temp != NULL) {
            if (temp->priority <= newPriority && temp->priority > oldPriority) {
                temp->priority -= 1;
            }
            temp = temp->next;
        }
    }

    // Step 4: Update the task's priority
    target->priority = newPriority;
    target->next = NULL;

    // Step 5: Reinsert into the sorted list at the new priority
    if (head == NULL || target->priority < head->priority) {
        target->next = head;
        head = target;
    } else {
        task* insertPos = head;
        while (insertPos->next != NULL && insertPos->next->priority <= target->priority) {
            insertPos = insertPos->next;
        }
        target->next = insertPos->next;
        insertPos->next = target;
    }

    printf("Task priority changed successfully.\n");
}


//Showing the next task in list
void viewNextTask(){
    if(head == NULL){
        printf("No task for you, enjoy your free time!\n");
        return;
    }
    printf("Next task: ");
    printf("ID: %d | Name: %s | Priority: %d | Deadline: %s | Category: %s\n",head->id, head->name, head->priority, head->deadline, head->category);
}


//Marking a task as complete and removing it from the list
void markAsComplete(int id) {
    if (head == NULL) {
        printf("\nNo tasks available to complete.\n");
        return;
    }

    task* current = head;
    task* prev = NULL;
    int deletedPriority = -1;

    // Find the task with the given ID
    while (current != NULL && current->id != id) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("\nTask with ID %d not found.\n", id);
        return;
    }

    // Store the priority of the task being removed
    deletedPriority = current->priority;

    // Remove the task
    if (prev == NULL) {
        head = current->next;
    } else {
        prev->next = current->next;
    }

    free(current);
    printf("\nTask with ID %d marked as complete and removed.\n", id);

    // Shift priorities of remaining tasks
    task* temp = head;
    while (temp != NULL) {
        if (temp->priority > deletedPriority) {
            temp->priority -= 1;
        }
        temp = temp->next;
    }
}


//Displaying tasks in tabular form
void DisplayTasks() {
    task* current = head;

    if (current == NULL) {
        printf("\nNo tasks to display.\n");
        return;
    }

    // Print table header
    printf("\n+------+----------------------+----------+------------+------------------+\n");
    printf("| ID   | Task Name            | Priority | Deadline   | Category         |\n");
    printf("+------+----------------------+----------+------------+------------------+\n");

    // Print each task in a formatted row
    while (current != NULL) {
        printf("| %-4d | %-20s | %-8d | %-10s | %-16s |\n",current->id,current->name,current->priority,current->deadline,current->category);
        current = current->next;
    }

    printf("+------+----------------------+----------+------------+------------------+\n");
}


//Segregating tasks according to their category (eg: Personal or work related tasks)
void filterbycategory(){
    char searchcategory[100];
    printf("Enter category to filter: ");
    getchar();
    fgets(searchcategory, sizeof(searchcategory), stdin);

    //changing the new line character to null character to mark the end of string
    size_t len = strlen(searchcategory);
    if (len > 0 && searchcategory[len - 1] == '\n') {
        searchcategory[len - 1] = '\0';
    }

    task* current = head;
    int flag = 0;

    //displaying tasks in the given category
    printf("Tasks in category: %s\n",searchcategory);
    while(current != NULL){
        if(strcmp(current->category,searchcategory) == 0){
            printf("ID: %d | Name: %s | Priority: %d | Deadline: %s | Category: %s\n",current -> id, current -> name, current -> priority, current -> deadline, current -> category);
            flag = 1;
        }
        current = current -> next;
    }
    if (flag == 0){
        printf("No tasks found in this category\n");
    }
}

//The main function which gives the user a menu from which they can choose what function they want to perform
int main(){
    int ch;
    int id;
    int priority;
    char name[100];
    char deadline[100];
    char category[100];

    while(1){
        printf("--- Welcome to Smart Task Scheduler ---\n");
        printf("What would you like to do!?\n1 - Add Task\n2 - View next task\n3 - Complete Task\n4 - Display Tasks\n5 - Filter Tasks by Category\n6 - Change priority of a task\n7 - Exit\n");
        scanf("%d",&ch);
        if(ch==1){
            printf("Enter Task ID: ");
            scanf("%d", &id);
            printf("Enter Task Name: ");
            scanf(" %[^\n]s", name);
            printf("Enter Priority (lower = higher priority): ");
            scanf("%d", &priority);
            printf("Enter Deadline: ");
            scanf(" %[^\n]s", deadline);
            printf("Enter Category: ");
            scanf(" %[^\n]s", category);
            insertTask(id, name, priority, deadline, category);
        }
        else if(ch==2){
            viewNextTask();
        }
        else if(ch==3){
            int id1;
            printf("Enter the id of the task to be marked as complete\n");
            scanf("%d",&id1);
            markAsComplete(id1);
        }
        else if(ch==4){
            DisplayTasks();
        }
        else if(ch==5){
            filterbycategory();
        }
        else if(ch==6){
            int oldPriority;
            int newPriority;
            printf("Enter the old priority of the task\n");
            scanf("%d",&oldPriority);
            printf("Enter the new priority of the task\n");
            scanf("%d",&newPriority);
            changePriority(oldPriority,newPriority);
        }
        else if(ch==7){
            break;
        }
        else{
            printf("Enter a valid choice\n");
        }
    }
    return 0;
}