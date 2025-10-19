#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "sleep.h"// i didnt use it 
#include "save.h"  
#include "tree.h"
#define MAX_ROBOTS 50
#define MAX_TASK 1000
#define MAX_QUEUE 1000 
//robot stuff--------------------------------------------------
typedef enum {IDLE,WORKING,_ERROR} RobotStatus;
typedef struct {
    int Id;
    char name[50];
    RobotStatus status;
} Robot;
Robot robots[MAX_ROBOTS];//struct of robots
int robot_index=0;
//task stuff------------------------------------------------------
typedef enum{PENDING,In_queue,IN_PROGRESS,COMPLETED}TaskStatus;
typedef struct task{
    int Id;
    char Name[50];
    int duration;
    TaskStatus status;
    int assigned_robot_id;
}Task;
Task tasks[MAX_TASK]; // struct of tasks
int taskindex=0;
//queue structures===============================================
typedef struct node{
int value;
struct node *next;
}node;
typedef struct {
   struct node *front, *rear;
}QUEUE;
QUEUE *Taskqueue; //this is a global pointer to queue
int queue_size_tracker=0;//to track the size of the queue
void enqueue(int data){
    //check if the queue is full 
    if(queue_size_tracker==MAX_QUEUE-1){
        printf("\nError: the queue is full ,please try later...");
        return;
    }
    node *new_node=(node*)malloc(sizeof(node));
    if(new_node==NULL){
        printf("\nMemory allocation failed!\n");
        exit(1);  
    }
    new_node->value=data;
    new_node->next=NULL;
    queue_size_tracker++;//increment queue index
    //checks if the queue is empty, if yes it set front and rear to point to the new_node adress
    if(Taskqueue->front==NULL){
        Taskqueue->front=Taskqueue->rear=new_node;
        return;
    }
    //front->1->3 *= rear
    //this increments rear : front->1>3>new node value *= rear
    Taskqueue->rear->next=new_node;
    Taskqueue->rear=new_node;
}
int dequeue(){
    if(queue_size_tracker==0 || Taskqueue->front==NULL){
        printf("\nError: queue already empty");
        return -1;
    }
    int task_id=Taskqueue->front->value;//here the value in the queue is task id
    node *temp=Taskqueue->front;
    Taskqueue->front=Taskqueue->front->next;
    //update rear if front equals null this happens only when the size is 1
    if(Taskqueue->front==NULL){
        Taskqueue->rear =NULL;
    }
        free(temp);
        queue_size_tracker--;
        return task_id;
}
typedef struct component{
    char component_name[50];
    int quantity;
}component;
component components[10];
//stack structures=======================================================
typedef struct stack_node{
    int task_id;
    struct stack_node *next;
}stack_node;
stack_node *Top=NULL;

void push(int task_id){
    stack_node *new_node=(stack_node*)malloc(sizeof(stack_node));
    if(new_node==NULL){
        printf("Memory allocation failed for stack node!\n");
        return;
    }
    new_node->task_id=task_id;
    if(Top==NULL){
        Top=new_node;
        Top->next=NULL;
        return ;
    }
    new_node->next=Top;
    Top=new_node;
}
int pop(){
    if(Top==NULL){

       return -1;
    }
    int id=Top->task_id;
    stack_node *temp=Top;
    Top=Top->next;
    free(temp);
    return id;
}
bool isempty(){
    return Top==NULL;
}

int top(){
    if(isempty) // This should be isempty(), not isempty
        exit(-1);
    return Top->task_id;
}
//undo last task===============================

void undo_last_task(){
    if(isempty()){
        printf("\nError: no task to undo!\n");
        return;
    }
    int task_id=pop();
    int i=-1;
    for(i=0;i<MAX_TASK;i++){
        if(tasks[i].Id==task_id)break;
    }
    if(i>-1){
        tasks[i].status=PENDING;
    }
    
}
//manage robots all functions=================================

int robot_sub_menu(){
    int n;
    printf("\n======= Manage Robots =======");
    printf("\n1. Add New Robot");
    printf("\n2. Edit Robot Information");
    printf("\n3. Delete Robot");
    printf("\n4. View Robot by ID");
    printf("\n5. List All Robots");
    printf("\n6. Search Robots by Status (Idle/Working/Error)");
    printf("\n7. Show Robot Work History (Tasks completed)");
    printf("\n8. Reset Robot Status");
    printf("\n9. Return to Main Menu");
    printf("\nPlease enter your choice: ");
    scanf("%d",&n);
    return n;
}
//this is the main menu

int display_menu(){
    int n;
    printf("\n=========CAR FACTORY MENU========");
    printf("\n1. Manage Robots");
    printf("\n2. Manage Tasks");
    printf("\n3. View & Control Task Queue");
    printf("\n4. Assign Task to Robot");
    printf("\n5. Undo Last Task ");
    printf("\n6. Display Factory Structure Tree");
    printf("\n7. View Production Summary");
    printf("\n8. Save Session to File");
    printf("\n9. Load Session from File");
    printf("\n10. Exit");
    printf("\nPlease enter your choice ");
    scanf("%d",&n);
    return n;
}
void add_robot(){
    int id;
if(robot_index == MAX_ROBOTS-1){
    printf("\n Error :the robots are full");
    return;
}
printf("\nenter robot id :");
scanf("%d",&id);
for (int i = 0; i < robot_index; i++) {
    if(robots[i].Id == id) {
        printf("\nError: Robot ID already exists.\n");
        return;
    }
}
robots[robot_index].Id=id;
printf("\nenter robot name :");
scanf("%s",robots[robot_index].name);
robots[robot_index].status=IDLE;
robot_index++;
}
void edit_robot() {
    int robot_id;
    printf("\nEnter robot ID to edit: ");
    scanf("%d", &robot_id);
    int i;
    for(i = 0; i < robot_index; i++) {
        if (robots[i].Id == robot_id) {
            break;
        }
    }
    if(i == robot_index){
        printf("\nError: Robot with ID %d not found.\n", robot_id);
        return;
    }
    printf("\nEditing robot: %s\n", robots[i].name);
    printf("\n1. Change Name\n2. Change Status\nEnter choice: ");
    int choice;
    scanf("%d",&choice);
    if(choice == 1) {
        printf("Enter new name: ");
        scanf("%s", robots[i].name);
        printf("Robot name updated successfully.\n");
    }else if(choice == 2) {
        printf("Enter new status (0 = IDLE, 1 = WORKING, 2 = ERROR): ");
        int status;
        scanf("%d", &status);
        robots[i].status = (RobotStatus)status;
        printf("Robot status updated successfully.\n");
    }else{
        printf("Invalid choice.\n");
    }
}
void delete_robot() {
    int id;
    printf("\nEnter robot id to delete :");
    scanf("%d",&id);
    int i;
    //search
    for(i=0; i<robot_index ;i++){
        if(robots[i].Id==id){
            break; 
        }
    }
    //if the id false
    if(i == robot_index){
        printf("\nError: robot not found");
        return;
    }
    for(i;i <robot_index-1 ; i++){
        robots[i].Id=robots[i+1].Id;
       strcpy(robots[i].name,robots[i+1].name);
       robots[i].status = robots[i+1].status;
    }
    robot_index--;
    printf("\nRobot with ID %d deleted successfully.\n",id);
}
void view_robot_by_id(){
    int id;
    printf("\nEnter robot id to see:");
    scanf("%d",&id);
    for(int i=0; i<robot_index;i++){
        if(robots[i].Id == id){
            printf("\n====ROBOT INFO====");
            printf("\n ID: %d",robots[i].Id);
            printf("\n NAME: %s",robots[i].name);
            printf("\n STATUS: ");
            if (robots[i].status == IDLE) printf("IDLE");
            else if (robots[i].status == WORKING) printf("WORKING");
            else if (robots[i].status == _ERROR) printf("ERROR");
            return;
        }
    }
    printf("\nErroc : robot with ID %d not found",id);
}
void list_all_robots(){
    if(robot_index==0){
        printf("\nThere is no robot");
        return;
    }
    printf("\n======LIST======");
    for(int i=0 ;i<robot_index;i++){
        printf("\n***Robot %d***",i+1);
        printf("\nID :%d",robots[i].Id);
        printf("\nName :%s",robots[i].name);
        if(robots[i].status == IDLE)printf("\nIDLE");
        else if(robots[i].status == WORKING)printf("\nWORKING");
        else if(robots[i].status == _ERROR)printf("\nERROR");
    }
}
void search_robots_by_status(){
    if (robot_index == 0) {
        printf("\nError: your factory is empty");
        return;
    }
    int choice;
    bool stay=true;
    while(stay){
        printf("\n====Search Robots by Status====");
        printf("\n1. IDLE");
        printf("\n2. WORKING");
        printf("\n3. ERROR");
        printf("\n4. Return");
        printf("\nYour final choice : ");
        scanf("%d",&choice);
        printf("\n===ROBOTS WITH STATUS");
        switch (choice)
        {
        case 1:
            printf("\n===ROBOTS WITH STATUS IDLE===");
            stay=false;
            break;
        case 2:printf("\n===ROBOTS WITH STATUS WORKING===");
            stay=false; 
            break;
        case 3:
        printf("\n===ROBOTS WITH STATUS ERROR===");
            stay=false;
        case 4: printf("\nreturning to the main menu");
                return;
                break;
        default:
            printf("\n invalide option please re-enter again");
            break;
        }
    }
    RobotStatus status = (RobotStatus)(choice); //casting to enumurator type
    int j=0;
    for(int i=0;i<robot_index;i++){
        if(robots[i].status==choice-1){
            printf("\n***Robot %d***",j+1);
            printf("\nID: %d",robots[i].Id);
            printf("\nNAme: %s",robots[i].name);
            if(robots[i].status == IDLE)printf("\nIDLE");
            else if(robots[i].status == WORKING)printf("\nWORKING");
            else if(robots[i].status == _ERROR)printf("\nERROR");
            j++;
        }
    }
    if(j==0)printf("\nNo robots found with this status.\n");
}
void reset_robot_status(){
    if(robot_index==0){
        printf("\nError: there is no robot");
        return;
    }
    for(int i=0;i<robot_index;i++){
        robots[i].status=IDLE;
    }
    printf("\nall robot have been reset to IDLE status");
}
void manage_robots(){
    int choice;
    while(1){
        choice=robot_sub_menu();
        switch(choice){
        case 1:
        printf("\nAdding New Robot...\n");
        add_robot();
        break;
        case 2:
        printf("\nEditing Robot Information...\n");
        edit_robot();
        break;
        case 3:
        printf("\nDeleting a Robot...\n");
        delete_robot();
        break;
        case 4:
        printf("\nViewing Robot by ID...\n");
        view_robot_by_id();
        break;
        case 5:
        printf("\nListing All Robots...\n");
        list_all_robots();
        break;
        case 6:
        printf("\nSearching Robots by Status...\n");
        search_robots_by_status();
        break;
        case 7:
        printf("\nShowing Robot Work History (Optional)...\n");
        // Optional future work: show_robot_history();
        break;
        case 8:
        printf("\nResetting Robot Status to IDLE...\n");
        reset_robot_status();
        break;
        case 9:
        printf("\nReturning to Main Menu...\n");
        return;
        break;
        default:
        printf("\nInvalid choice. Please enter a number between 1 and 9.\n");
    }
    }
}
//manage tasks all functions================================

int tasks_sub_menu(){
    int n;
    printf("\n======= Manage Tasks =======");
    printf("\n1. Add New Task");
    printf("\n2. Edit Task");
    printf("\n3. Delete Task");
    printf("\n4. View Task by ID");
    printf("\n5. List All Tasks");
    printf("\n6. Search Tasks by Status");
    printf("\n7. Return to Main Menu");
    printf("\nYour final choice : ");
    scanf("%d",&n);
    return n;
}
void add_task(){
    if(taskindex==MAX_TASK-1){
        printf("\nError: tasks full !!");
        return;
    }
    int id;
    printf("\nenter task id :");
    scanf("%d",&id);
    for(int i=0;i<taskindex;i++){
        if(tasks[i].Id==id){
            printf("\nError: task id already exists");
            return;
        }
    }
    tasks[taskindex].Id=id;
    printf("\nenter task name :");
    scanf("%s",&tasks[taskindex].Name);
    printf("\nenter task duration in seconds :");
    scanf("%d",&tasks[taskindex].duration);
    tasks[taskindex].status=PENDING;
    tasks[taskindex].assigned_robot_id = -1;
    taskindex++;
}
void edit_tasks(){
    if(taskindex==0){
        printf("\nError there is no taks");
        return;
    }
    int id;
    printf("\nenter task id to edit : ");
    scanf("%d",&id);
    int i;
    for(i=0;i<taskindex;i++){
        if(tasks[i].Id==id)break;
    }
    if(i == taskindex){
        printf("\nError: the is no task with id %d",id);
        return;
    }
    int n;
    printf("\n1. Change task Name\n2.change task duration\n3.Change task Status\n4.assign taks to robot ");
    printf("\nEnter choice:");
    scanf("%d",&n);
    int m;
    switch (n){
    case 1:
        printf("\nenter new task name :");
        scanf("%s",&tasks[i].Name);
        break;
    case 2:
        printf("\nenter new task duration :");
        scanf("%d",&tasks[i].duration);
        break;
    case 3:
        printf("\nstatus(0=pending 1=in progress 2=completed)");
        printf("\nyour final choice :");
        scanf("%d",&m);
        if(m>=0 && m<=2){
            tasks[i].status=(TaskStatus)m;//casting from int to enum
        }else{
            printf("Error :invalid status");
        }
        break;
    case 4:printf("\nenter robot Id to assign");
        scanf("%d",tasks[i].assigned_robot_id);
        tasks[i].status=IN_PROGRESS;
    default:
       printf("\nError :invalid option");
        break;
    }
}
void delete_task(){
    int id;
    if(taskindex==0){
        printf("\nError tasks already empty");
        return;
    }
    printf("\nEnter task id to delete :");
    scanf("%d",&id);
    int i;
    //search
    for(i=0; i<taskindex ;i++){
        if(tasks[i].Id==id){
            break; 
        }
    }
    //if the id false
    if(i == taskindex){
        printf("\nError: task not found");
        return;
    }
    for(i;i <taskindex-1 ; i++){
        tasks[i].Id=tasks[i+1].Id;
       strcpy(tasks[i].Name,tasks[i+1].Name);
       robots[i].status = robots[i+1].status;
       tasks[i].duration=tasks[i+1].duration;
       tasks[i].status=tasks[i+1].status;
       tasks[i].assigned_robot_id=tasks[i+1].assigned_robot_id;
    }
    taskindex--;
    printf("\ntask with ID %d deleted successfully.\n",id);
}
void view_task_by_id(){
    if(taskindex==0){
        printf("\nError: no tasks available!");
        return;
    }
    int id;
    printf("\nEnter task ID to view: ");
    scanf("%d",&id);
    for(int i=0;i<taskindex;i++) {
        if (tasks[i].Id == id) {
            printf("\n=== Task Details ===");
            printf("\nID: %d",tasks[i].Id);
            printf("\nname: %s",tasks[i].Name);
            printf("\nduration: %d seconds",tasks[i].duration);
            printf("\nstatus: ");
            switch (tasks[i].status) {
                case PENDING: printf("Pending"); break;
                case IN_PROGRESS: printf("In Progress"); break;
                case COMPLETED: printf("Completed"); break;
                default: printf("Unknown");
            }
            if (tasks[i].assigned_robot_id != -1) {
                printf("\nAssigned to Robot: %d", tasks[i].assigned_robot_id);
            }
            return;
        }
    }
    printf("\nError: Task not found!");
}
void list_all_tasks(){
    if (taskindex==0) {
        printf("\nNo tasks available!");
        return;
    }

    printf("\n=====All Tasks====", taskindex);
    for (int i = 0; i < taskindex; i++) {
        printf("\n****Task %d****", i+1);
        printf("\nID: %d", tasks[i].Id);
        printf("\nName: %s", tasks[i].Name);
        printf("\nDuration: %ds", tasks[i].duration);
        printf("\nStatus: ");
        switch (tasks[i].status) {
            case PENDING: printf("pending"); break;
            case IN_PROGRESS: printf("In progress"); break;
            case COMPLETED: printf("completed"); break;
        }
        if (tasks[i].assigned_robot_id!= -1) {
            printf("\nAssigned to Robot: %d", tasks[i].assigned_robot_id);
        }
    }
    printf("\n");
}
void search_tasks_by_status(){
    if(taskindex == 0) {
        printf("\nError: No tasks available!");
        return;
    }
    int status;
    printf("\n=== Search by Status ===");
    printf("\n0. Pending");
    printf("\n1. In Progress");
    printf("\n2. Completed");
    printf("\nEnter status number: ");
    scanf("%d",&status);
    if(status < 0 || status > 2) {
        printf("\nInvalid status!");
        return;
    }
    printf("\n====Tasks with Status: ");
    switch (status) {
        case 0: printf("Pending====");
         break;
        case 1: printf("In Progress===="); 
        break;
        case 2: printf("Completed====");
        
        break;
    }
    int j=0;
    for(int i=0;i < taskindex;i++) {
        if (tasks[i].status == status) {
            printf("\n***task %d***",j+1);
            printf("\nTask ID: %d",tasks[i].Id);
            printf("\nName: %s",tasks[i].Name);
            printf("\nDuration: %ds",tasks[i].duration);
            j++;
        }
    }
    if(j== 0){
        printf("\nNo tasks found with this status!");
    }else{
        printf("\nTotal found: %d task(s)",j);
    }
}
void manage_tasks(){
    while(1){
        int n=tasks_sub_menu();
        switch(n)
        {
        case 1:
            add_task();
            break;
        case 2:
            edit_tasks();
            break;
        case 3:
            delete_task();
            break;
        case 4:
            view_task_by_id();
            break;
        case 5:
            list_all_tasks();
            break;
        case 6:
            search_tasks_by_status();
            break;
        case 7:
            return;
        default:
            printf("\ninvalide choice !!!");
            break;
        }
    }
}
//manage task queues===========================================

int task_queue_submenu() {
    int n;
    printf("\n======Task Queue Control======");
    printf("\n1. View in Queue Tasks");
    printf("\n2.add task to queue");
    printf("\n3. return to main menu");
    printf("\nEnter choice: ");
    scanf("%d",&n);
    return n;
}
void view_pending_tasks(){
    if(Taskqueue->front==NULL ||queue_size_tracker==0){
        printf("\n the queue is empty , no tasks are pending");
        return;
    }
    int counter=0;
    printf("\nPending Tasks (%d in queue):\n", queue_size_tracker);
    node *current=Taskqueue->front;
    printf("\nthe queu has %d tasks",queue_size_tracker);
    while(current != NULL){
        int task_id=current->value;//the value stored here is task id
        printf("\n%d. task Id :%d",counter+1,current->value);
        counter++;
        current=current->next;
    }

}
void add_task_to_queue() {
    if(Taskqueue==NULL){
        printf("Error: Task queue not initialized!\n");
        return;
    }
    printf("taskindex = %d\n", taskindex);
    //First we list all pending tasks not already in queue
    printf("\n=== Available Tasks (Pending) ===\n");
    int available_tasks = 0;
    for(int i=0; i< taskindex;i++){
        //Check if task is pending and not already in queue
        if(tasks[i].status==PENDING){
            bool in_queue=false;//task is not in queue right now
            node *current=Taskqueue->front;
            while(current!=NULL){
                if(current->value==tasks[i].Id){//search in the queue if this task id exists
                    in_queue = true;//if yes then truee
                    break;
                }
                current=current->next;
            }
            if(!in_queue){//if its not in the queue print it
                printf("ID: %d | Name: %s | Duration: %ds\n",tasks[i].Id, tasks[i].Name, tasks[i].duration);
                available_tasks++;
            }
        }
    }
    if(available_tasks == 0){
        printf("\nNo pending tasks available to add to queue!\n");
        return;
    }
    //now the true adding part
    int task_id;
    printf("\nEnter task ID to add to queue....  ");
    printf("\nadd only from the id's above");
    printf("\nyour final choice :");
    scanf("%d",&task_id);
    int j=0;
    for(int i =0;i < taskindex; i++){
        if(tasks[i].Id==task_id&&tasks[i].status==PENDING){
            printf("\ntask added to queue");
            break;
        }
        j++;
    }
    tasks[j].status=In_queue;
    enqueue(task_id);
    printf("\ntask added to queue succesfully");
}
void view_and_control_task_queue(){
    int choice;
    
    while(1){
        choice=task_queue_submenu();
        switch(choice){
            case 1:
            view_pending_tasks();
            break;
            case 2:
            add_task_to_queue();
            break;
            case 3:
            return;
            break;
            default: printf("\ninvalid option, please try again");
            break;
        }
    }
}

//assign task to robot=====================

void assign_task_to_robot(){
    //Chek if there are tasks and robots available
    if(queue_size_tracker==0){
        printf("\nNo tasks in queue!\n");
        return;
    }
    if(robot_index==0){
        printf("\nError: No robots available!\n");
        return;
    }
    if(Taskqueue->front==NULL){
        printf("\nError: Task queue is empty. No tasks to assign.\n");
        return;
    }
    int task_id = Taskqueue->front->value;
    Task *task_ptr=NULL;
    for(int i=0;i<taskindex;i++){
        if(tasks[i].Id ==task_id){
            task_ptr= &tasks[i];//task pointer points to the  & of task[i]
            break;
        }
    }
    printf("\n===Task to Assign===");
    printf("\nID: %d", task_ptr->Id);
    printf("\nName: %s", task_ptr->Name);
    printf("\nDuration: %d seconds", task_ptr->duration);
    printf("\n======Available Robots (IDLE)=====\n");
    int i=-1;
    for( i=0;i<robot_index;i++){
        if(robots[i].status==IDLE){
            printf("\nRobot ID: %d, Name: %s",robots[i].Id,robots[i].name);
        }
    }
    if(i==0){
        printf("\nError: No available IDLE robots to assign.");
        return;
    }
    int robot_id;
    printf("\nEnter the ID of the robot to assign this task to: ");
    scanf("%d",&robot_id);
    //verify if the robot exist and idle
    Robot *chosen_robot = NULL;
    for(i=0;i<robot_index;i++){
        if(robots[i].Id==robot_id&&robots[i].status==IDLE){
            chosen_robot=&robots[i];//chosen robot poits to robots[i]
            break;
        }
    }
    if(chosen_robot==NULL){
        printf("\nError: Robot ID not found or robot is not IDLE.\n");
        return;
    }
    task_ptr->assigned_robot_id=chosen_robot->Id;
    task_ptr->status=COMPLETED;//i just assumed the robot finished in no time
    chosen_robot->status=IDLE;
    int taskid=dequeue();
    push(task_id);//need if user want to undo
}


//info about project=========================================================
void view_production_summary(){
    printf("\n========= Factory Process Simulation Explained =========\n");
    printf("\n1.  You create ROBOTS");
    printf("\n    - Robots are workers (EngineBot, PaintBot, etc.)");
    printf("\n    - Each robot has an ID, Name, and Status (IDLE/WORKING/ERROR)");
    //--------------------------------------------------------------
    printf("\n\n2.  You create TASKS");
    printf("\n    - Tasks are jobs in the factory (Install Engine, Paint Car, etc.)");
    printf("\n    - Tasks are added to the TASK QUEUE (like a production line)");
    //----------------------------------------------------------------
    printf("\n\n3.  Assign TASKS to IDLE ROBOTS");
    printf("\n    - The first available IDLE robot is assigned the next task");
    printf("\n    - The robot’s status becomes WORKING and task is removed from the queue");
    //---------------------------------------------------------------------
    printf("\n\n4.  ROBOT performs the TASK");
    printf("\n    - Task is executed (simulated by program)");
    printf("\n    - When done:");
    printf("\n        - Robot status = IDLE again");
    printf("\n        - Task is added to COMPLETED STACK (where you can undo history)");
    //---------------------------------------------------------------------------
    printf("\n\n5.  Undo Last Task");
    printf("\n    - You can UNDO the last completed task (pop from stack)");
    printf("\n    - It simulates cancelling the last factory operation");
    //---------------------------------------------------------------------
    printf("\n\n6.  View Production Summary");
    printf("\n    - See report of:");
    printf("\n        - All Robots + Status");
    printf("\n        - Tasks waiting in queue");
    printf("\n        - Tasks completed (history)");
    //--------------------------------------
    printf("\n\n7.  Save/Load Session");
    printf("\n    - Save = Store all robots/tasks/history to file");
    printf("\n    - Load = Restore everything later to continue work");
    //---------------------------------
    printf("\n\n==============================================================\n");
    printf("In simple words: You manage a  factory with robots + tasks!\n");
    printf("==================================================================\n");
}


int main(){
    int choice;
    //queue allocations==================
    queue_size_tracker=0;
    Taskqueue =(QUEUE*)malloc(sizeof(QUEUE));
    if(Taskqueue == NULL){
        printf("Memory allocation failed for queue!\n");
        return 1;
    }
    Taskqueue->front=NULL;
    Taskqueue->rear=NULL;
    //tree allocation ===========
    TreeNode* factory = buildFactoryTree();
    while(1){
        choice=display_menu();
        switch (choice) {
            case 1:
                manage_robots();
                break;
            case 2:
                manage_tasks();
                break;
            case 3:
                view_and_control_task_queue();
                break;
            case 4:
                assign_task_to_robot();
                break;
            case 5:
                undo_last_task();
                break;
            case 6:
                printTree(factory);
                break;
            case 7:
                view_production_summary();
                break;
            case 8:
                save_session();
                break;
            case 9:
                load_session();
                break;
            case 10:
                printf("Exiting program...\n");
                exit(-1);
                break; 
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }

    }
}
