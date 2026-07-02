#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_USERS 10
#define MAX_APPOINTMENTS 10
#define MAX_SLOT_SIZE 10
#define MAX_CUSTOM_DOCS 10

// USERS
char users[MAX_USERS][30];
char passwords[MAX_USERS][30];
char fullNames[MAX_USERS][50];
char occupations[MAX_USERS][50];
char ID[MAX_USERS][20];
char IDnum[MAX_USERS][20];
int userCount = 0;
//appointments
char appointments[MAX_APPOINTMENTS][3][30]; // i used 3d array to store time,docs, and fee that stored in [3]
int appointmentStatus[MAX_APPOINTMENTS];    // 0=pending, 1=accepted, 2=declined, 3=pending custom fee
int appointmentOwner[MAX_APPOINTMENTS];     // index of user
int appointmentCount = 0;
//slots
char availableSlots[MAX_SLOT_SIZE][30];
int slotUsed[MAX_SLOT_SIZE]; // 0 = available, 1 = used
int availableSlotCount = 0;
//pre defined documents
char predefinedDocs[4][30] = {"BIR", "Business Permit", "Cedula", "Barangay Clearance"};
int predefinedPrices[4] = {100, 500, 50, 150};
//custom documents
char customDocs[MAX_CUSTOM_DOCS][30];
int customDocPrices[MAX_CUSTOM_DOCS];
int customDocCount = 0;

void registerUser() { //registration function
    if (userCount >= MAX_USERS) {
        printf("Max user limit reached.\n");
        return;
    }
    FILE *file = fopen("UserINFO.txt","a"); //file handling declaration
    if(file == NULL){
        printf("Error opening file.\n");
    }
    printf("Username: ");
    fgets(users[userCount], sizeof(users[userCount]), stdin);
    users[userCount][strcspn(users[userCount], "\n")] = 0;

    printf("Password: ");
    fgets(passwords[userCount], sizeof(passwords[userCount]), stdin);
    passwords[userCount][strcspn(passwords[userCount], "\n")] = 0;

    printf("Full Name: ");
    fgets(fullNames[userCount], sizeof(fullNames[userCount]), stdin);
    fullNames[userCount][strcspn(fullNames[userCount], "\n")] = 0;

    printf("Occupation: ");
    fgets(occupations[userCount], sizeof(occupations[userCount]), stdin);
    occupations[userCount][strcspn(occupations[userCount], "\n")] = 0;

    printf("Enter specific ID type: ");
    fgets(ID[userCount], sizeof(ID[userCount]), stdin);
    ID[userCount][strcspn(ID[userCount], "\n")] = 0;

    printf("Enter ID no.: ");
    fgets(IDnum[userCount],sizeof(IDnum[userCount]), stdin);
    IDnum[userCount][strcspn(IDnum[userCount], "\n")] = 0;

    fprintf(file,"\n");
    fprintf(file,"Username: %s\n",users[userCount]);
    fprintf(file,"Password: %s\n",passwords[userCount]);
    fprintf(file,"Full Name: %s\n",fullNames[userCount]);
    fprintf(file,"Occupation: %s\n",occupations[userCount]);
    fprintf(file,"ID type: %s\n",ID[userCount]);
    fprintf(file,"ID no.: %s\n",IDnum[userCount]);
    fprintf(file,"\n");

    userCount++; //this will increment when there is another user

    fclose(file);

    system("cls");

    printf("Registered successfully!\n");
}
int loginUser() { //log in function
    char username[30], password[30];
    printf("Username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0;
    printf("Password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;

    system("cls");

    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i], username) == 0 && strcmp(passwords[i], password) == 0) //check if the input is matched in the register info
            return i;
    }
    return -1; //exits if not
}
int loginAdmin() { //log in admin function
    char username[30], password[30];
    printf("Admin Username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0;
    printf("Admin Password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;
    system("cls");
    return strcmp(username, "admin") == 0 && strcmp(password, "adminpass") == 0; //pre defined admin account
}
void setAvailabilitySlots() { //this function is used by the admin to set available slot for the user
    printf("Enter number of slots: ");
    scanf("%d", &availableSlotCount); //it will store in the availableslot variable
    getchar();
    system("cls");
    for (int i = 0; i < availableSlotCount; i++) { //will loop on how many available slots are
        printf("Slot %d (e.g. '2025-05-05 10:00 AM'): ", i + 1);
        fgets(availableSlots[i], sizeof(availableSlots[i]), stdin);
        availableSlots[i][strcspn(availableSlots[i], "\n")] = 0;
        slotUsed[i] = 0; //resetting the slot to available
    }
}
int getPredefinedPrice(char doc[]) { //setting the pre defined price of the docs
    for (int i = 0; i < 4; i++) {
        if (strcmp(predefinedDocs[i], doc) == 0) { //if the document matches one of the pre-docs
            return predefinedPrices[i];   //using strcmp it returns from the corresponding price from pre def price
        }
    }
    for (int i = 0; i < customDocCount; i++) { //this is for the custom document that the user get
        if (strcmp(customDocs[i], doc) == 0) {
            return customDocPrices[i];
        }
    }
    return -1; //if not found it return to -1 to indicate that it's not found
}
int isSlotAvailable(char *slot) {
    for (int i = 0; i < availableSlotCount; i++) {
        if (!slotUsed[i] && strcmp(slot, availableSlots[i]) == 0) //checks if the input slot matches one on the list
            return 1; //both conditions are true it means the requested slot exist and free
    }
    return 0; //return 0 if not available
}
void freeSlot(char *slot) { //this loops all through the slots stored in availableslot variable
    for (int i = 0; i < availableSlotCount; i++) {
        if (strcmp(slot, availableSlots[i]) == 0) { //compare each slot with the provided slot by the admin using strcmp
            slotUsed[i] = 0; //mark the slot as available
            return; //exits the function early
        }
    }
}
void requestAppointment(int userIndex) { //used for requesting appointments
    if (appointmentCount >= MAX_APPOINTMENTS) { //checks if the appoinment count still has a slot in the pre define appointments
        printf("Max appointment limit reached.\n");
        return;
    }
    printf("Available Slots:\n");  //shows the available slots
    int valid = 0;
    for (int i = 0; i < availableSlotCount; i++) { //loops through all the available slot and prints the unused (slotUsed[i] == 0)
        if (!slotUsed[i]) {
            printf("%d. %s\n", i + 1, availableSlots[i]);
            valid = 1; //it sets to valid = 1 to indicate atleast one is available
        }
    }

    if (!valid) { //check if theres available slot found if not the loop ends
        printf("No slots available.\n");
        return;
    }
    int slotChoice; //this block handles the user input for choosing date and time slot ensures that the choice is valid
    printf("Choose slot number: ");
    scanf("%d", &slotChoice);
    getchar();
    system("cls");
    printf("DOCUMENTS: \n");
    if (slotChoice < 1 || slotChoice > availableSlotCount || slotUsed[slotChoice - 1]) { //check if there's not less than the first slot, not beyond the lists of the slots, also the chosen slot must be available
        printf("Invalid slot.\n");
        return; //if the conditions fails it exits the function
    }

    for (int i = 0; i < 4; i++) { //it loops until 4 because there are 4 pre def docs
        printf("%d. %s (price:%d)\n", i + 1, predefinedDocs[i], predefinedPrices[i]); //prints the predefined docs and their prices
    }

    printf("5. Other\n"); //for custom document

    int docChoice; //set for custom document
    printf("Select document type: "); //ask for the pre defined documents
    scanf("%d", &docChoice);
    getchar();

    char doc[30];
    int fee = 0; //holds the document price

    if (docChoice >= 1 && docChoice <= 4) { //checks if the input is only 1 til 4 (BIR, cedula, business permit, baranggay clearance
        strcpy(doc, predefinedDocs[docChoice - 1]);
        fee = predefinedPrices[docChoice - 1]; //copies the name and fee of the selected predef docs into local variable
    } else if (docChoice == 5) { //if the user will get custom docs
        printf("Enter custom document name: ");
        fgets(doc, sizeof(doc), stdin);
        doc[strcspn(doc, "\n")] = 0;
        fee = getPredefinedPrice(doc); //check if the this custom document already has the price
       system("cls");
    if (fee == -1) { //used to indicate a "pending status" status for the appointment
        strcpy(appointments[appointmentCount][2], "Pending"); //[2] because the 0 and 1 is time or slot, then user info and the 2 is for status
        appointmentStatus[appointmentCount] = 3; //3 if for the pending custom fee case in switch case
    } else {
        sprintf(appointments[appointmentCount][2], "%d", fee); //i used the sprintf to convert the fee(because it's set in a int) into a string and store it in the appointments array
        appointmentStatus[appointmentCount] = 0; //0 for pending
        }
    } else {
        printf("Invalid document choice.\n");
        return; //exits
    }
    strcpy(appointments[appointmentCount][0], availableSlots[slotChoice - 1]); //copies the chosen slot into the appointment record
    strcpy(appointments[appointmentCount][1], doc); //copies the document name into the second part

    if (fee != -1 && docChoice != 5) {
        sprintf(appointments[appointmentCount][2], "%d", fee); //if the fee is valid and not custom document it will save the fee as string into [2]
        appointmentStatus[appointmentCount] = 0; // = 0; because it's pending
    }
    appointmentOwner[appointmentCount] = userIndex; //this will link to the user who created it
    slotUsed[slotChoice - 1] = 1;  //this will prevent anyone from booking the slot
    appointmentCount++; //moves the index forward

    printf("Appointment request submitted.\n");
}

void viewAppointments(int userIndex, int isAdmin) { //display the list appointments either for specific user and admin
    for (int i = 0; i < appointmentCount; i++) { //goes all through the existing appointments
        if (isAdmin || appointmentOwner[i] == userIndex) { //if the viewer is admin it will show all nonetheless the appointment owner
            printf("\n%d. Name: %s | Occupation: %s\n", i + 1, fullNames[appointmentOwner[i]],occupations[appointmentOwner[i]]);
            printf("   Date and time: %s | Doc: %s | Fee: %s | Status: ",appointments[i][0], appointments[i][1], appointments[i][2]);

            switch (appointmentStatus[i]) {     /* i used a switch here because appointment
                status is enumerated like an integer 0 to 4 representing a specific status. it has fixed set values, and each one needs an output,
                also switch case is more efficient and organized compare to if else */
                case 0: printf("Pending\n");
                 break;
                case 1: printf("Accepted\n");
                 break;
                case 2: printf("Declined\n");
                 break;
                case 3: printf("Pending Custom Fee\n");
                 break;
                case 4: printf("Canceled\n");
                 break;
            }
        }
    }
}

void editOrCancelAppointment(int userIndex) { //this function is for editing or canceling appointments of the user
    printf("\nYour Appointments:\n");
    int indexes[MAX_APPOINTMENTS]; //this will stores the indexes in the appointments array
    int count = 0;

    for (int i = 0; i < appointmentCount; i++) {
        if (appointmentOwner[i] == userIndex && appointmentStatus[i] != 4) {
            printf("\n%d. Name: %s | Occupation: %s\n", count + 1, fullNames[appointmentOwner[i]],occupations[appointmentOwner[i]]);
            printf("\tDate and Time: %s | Doc: %s | Fee: %s | Status: ", appointments[i][0], appointments[i][1], appointments[i][2]);

            switch (appointmentStatus[i]) {
                case 0:
                    printf("Pending");
                 break;
                case 1:
                    printf("Accepted");
                 break;
                case 2:
                    printf("Declined");
                 break;
                case 3:
                    printf("Pending Custom Fee");
                 break;
            }
            printf("\n");
            indexes[count++] = i; //this will saves the real index of each appointments so the user can pick from the list
        }
    }
    if (count == 0) { //checks any appointments exists. if none found it will exit early
        printf("No editable or cancellable appointments.\n");
        return;
    }
    printf("Enter number of appointment to modify (0 to cancel): "); // asks the user that appointment to modify or cancel
    int choice;
    scanf("%d", &choice);
    getchar();
    system("cls");

    if (choice < 1 || choice > count){ // if its less than 1 it will not select any valid appointment or greater than the count
        printf("Cancelled.\n");
        return; //exit
    }

    int index = indexes[choice - 1];  //this will make the user's selection back to the real index in appointment array

    printf("1. Cancel Appointment\n2. Edit Appointment\nChoice: ");
    int action;
    scanf("%d", &action);
    getchar();

    system("cls");

    if (action == 1) { //if the user choose 1 it will cancel and also calls the freeslot function to release date and time [0]
        freeSlot(appointments[index][0]);
        appointmentStatus[index] = 4; // Canceled
        printf("Appointment canceled.\n");
    } else if (action == 2) { // this will edit the appointment of the user and the appointments only be edited if their status is pending [0] or pending custom fee [3]
        if (appointmentStatus[index] != 0 && appointmentStatus[index] != 3) {
            printf("Only pending and canceled appointments can be edited.\n");
            return; //exit
        }
        printf("Available Slots:\n"); //loop all through the slot
        int valid = 0; //it will set in 1 when there's atleast one available slot
        for (int i = 0; i < availableSlotCount; i++) {
            if (!slotUsed[i]) { //if its true it shows all the slot
                printf("%d. %s\n", i + 1, availableSlots[i]);
                valid = 1;
            }
        }
        if (!valid) { //if not found
            printf("No available slots.\n");
            return;
        }
        int newSlot; //sets new slot
        printf("Choose new slot number: ");
        scanf("%d", &newSlot);
        getchar();
        system("cls");

        if (newSlot < 1 || newSlot > availableSlotCount || slotUsed[newSlot - 1]) { //this condition will run if there must be positive choice within the list of defined slots and also the chosen slot is not booked
            printf("Invalid slot.\n");
            return; //exit
        }
        freeSlot(appointments[index][0]); //passes the current time slot of the appointment to mark as available again
        strcpy(appointments[index][0], availableSlots[newSlot - 1]); //copies the newly selected slot into the appointments time and date field
        slotUsed[newSlot - 1] = 1; //prevents the slot from being doubled
        printf("Appointment updated successfully.\n");
    } else {
        printf("Invalid action.\n");
    }
}

void approveAppointments() { //this function will be used by the admin
    FILE *historyFile = fopen("appointments_history.txt", "a"); //declares the file for the history of appointments will stored in
    if (historyFile == NULL) {
        printf("Error opening history log.\n");
        return;
    }
    while (1) { //it will stop until the admin chooses to log out
        int pending = 0;
        printf("\nPending Appointments:\n");
        for (int i = 0; i < appointmentCount; i++) {
            if (appointmentStatus[i] == 0 || appointmentStatus[i] == 3) { //it looks for appointments with pending and pending custom fee
                pending = 1; //found
                printf("%d. Full Name: %s | Doc: %s | Time: %s | Fee: %s | Status: ", i + 1,  fullNames[appointmentOwner[i]], appointments[i][1], appointments[i][0],appointments[i][2]);

                if (appointmentStatus[i] == 0) //this will show the appointments is pending
                    printf("Pending\n");
                else //otherwise, it must be 3, which is for pending appointments that needs a custom fee
                    printf("Pending Custom Fee\n");
            }
        }
        if (!pending) {
            printf("No pending appointments.\n");
            break; //this will exit the loop early if there's no pending appointments
        }
        printf("\nEnter appointment number to approve/decline or 0 to Exit: "); //asks the admin if it wants to approve, declined, or just leave it
        int choice;
        scanf("%d", &choice);
        getchar();
        system("cls");
        if (choice == 0) {
            break; //if the admin enters 0 it will exit automatically
        } else if (choice < 1 || choice > appointmentCount || (appointmentStatus[choice - 1] != 0 && appointmentStatus[choice - 1] != 3)) { //this will validate the admin's appointment selection
            printf("Invalid choice.\n");
        } else {
            printf("1. Approve\n2. Decline\nChoice: "); //ask the admin to choose
            int action;
            scanf("%d", &action);
            getchar();
            system("cls");

            char *status; //will used in file handling
            if(action == 1){
                status = "Accepted";
            }else{
                status = "Declined";
            }

            if (action == 1) {
                if (appointmentStatus[choice - 1] == 3) { //the fee will be stored as string in appointments dcs
                    printf("Enter fee for custom doc '%s': ", appointments[choice - 1][1]); //ask the admin to input a fee in the custom docs
                    int fee;
                    scanf("%d", &fee);
                    getchar();
                    system("cls");
                    sprintf(appointments[choice - 1][2], "%d", fee); //this will convert the fee(int) into a string then it will be stored in [2]

                    int exists = 0; //this will loop all through the list of custom docs to see if the document is already known
                    for (int j = 0; j < customDocCount; j++) {
                        if (strcmp(customDocs[j], appointments[choice - 1][1]) == 0)
                            exists = 1; //if it's already in the list it don't need to add again
                    }
                    if (!exists) { //if its a new document
                        strcpy(customDocs[customDocCount], appointments[choice - 1][1]); //copies the name of the custom docs in the appointments
                        customDocPrices[customDocCount] = fee; //saves it in customDocprice
                        customDocCount++; //increment to track how many custom docs exit
                    }
                }
                appointmentStatus[choice - 1] = 1; // Accepted
                printf("Appointment accepted!\n");
                fprintf(historyFile,"\n");
                fprintf(historyFile, "Name: %s\nDoc: %s\nTime: %s\nFee: %s\nStatus: %s\n",fullNames[appointmentOwner[choice - 1]], appointments[choice - 1][1], appointments[choice - 1][0],appointments[choice - 1][2],status);
                fprintf(historyFile,"\n");
            } else if (action == 2) {
                appointmentStatus[choice - 1] = 2; // Declined
                printf("Appointment declined!\n");
                fprintf(historyFile,"\n");
                fprintf(historyFile, "Name: %s\nDoc: %s\nTime: %s\nFee: %s\nStatus: %s\n",fullNames[appointmentOwner[choice - 1]], appointments[choice - 1][1], appointments[choice - 1][0],appointments[choice - 1][2],status);
                fprintf(historyFile,"\n");
            } else {
                printf("Invalid action.\n");
            }
        }
    }
    fclose(historyFile);
}

void adminMenu() { //this is for the features of the admin
    while (1) {
        printf("\nAdmin Menu:\n");
        printf("1. Set Availability Slots\n");
        printf("2. View Appointments\n");
        printf("3. Approve/Decline Appointments\n");
        printf("4. Log Out\n");

        int choice;
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        system("cls");

        switch (choice) {
            case 1:
                setAvailabilitySlots();
                break;
            case 2:
                viewAppointments(-1, 1); // View all appointments (admin mode)
                break;
            case 3:
                approveAppointments();
                break;
            case 4:
                return; // Exit admin menu
            default:
                printf("Invalid choice!\n");
        }
    }
}

void userMenu(int userIndex) { //for the user
    while (1) {
        printf("\nUser Menu:\n");
        printf("1. Request Appointment\n");
        printf("2. View Appointments\n");
        printf("3. Edit or Cancel Appointment\n");
        printf("4.log out\n");

        int choice;
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        system("cls");

        switch (choice) {
            case 1:
                requestAppointment(userIndex);
                break;
            case 2:
                viewAppointments(userIndex, 0); // View user appointments
                break;
            case 3:
                editOrCancelAppointment(userIndex);
                break;
            case 4:
                return;
        }
    }
}

    int main() {
        while (1) { //main menu
            printf("\n1. Register User\n");
            printf("2. Log In User\n");
            printf("3. Log In Admin\n");
            printf("4. Exit\n");

            int choice;
            printf("Enter choice: ");
            scanf("%d", &choice);
            getchar();

            system("cls");

            switch (choice) {
                case 1: //runs the registration
                    registerUser();
                    break;
                case 2: { //the log in user will invoke if
                    int userIndex = loginUser();
                    if (userIndex != -1) { //condition if its correct credentials or not
                        printf("Logged in successfully!\n");
                        userMenu(userIndex); //moves in the user menu functions
                    } else {
                        printf("Invalid login credentials.\n");
                    }
                    break;
                }
                case 3:
                    if (loginAdmin()) {  //if its correct
                        printf("Logged in as admin!\n");
                        adminMenu(); //move in the admin menu
                    } else {
                        printf("Invalid admin credentials.\n");
                    }
                    break;
                case 4:
                    printf("Exiting system.\n");
                    return 0; // Exit the program
                default:
                    printf("Invalid choice!\n");
            }
        }

}
