#include<stdio.h>
#include "contact.h"
#include <ctype.h>
#include <string.h>
/* Function definitions */

int load_contact(struct Address_book *addressbook);

void init_intitalization(struct Address_book *addressbook)
{
    load_contact(addressbook); 
}
int create_contact(struct Address_book *addressbook)
{
    char name[30], phone[11], email[35];

    while (1)
    {
        printf("Enter the name : ");
        scanf(" %[^\n]", name);

        if (!validate_name(name, addressbook))
        {

            printf("Invalid name! Name must:\n");
            printf(" - Contain only letters, numbers, and spaces\n");
            printf(" - Contain at least one letter (not just numbers)\n");

            char ch;
            printf("Do you want to try again? (y/n): ");
            scanf(" %c", &ch);

            if (ch == 'y' || ch == 'Y')
            continue; // go back to ask name again
            else
            return -1; // exit function if user says no
        }
        break; // name valid, exit loop
    }

while (1)
{
    int duplicate = 0;
    printf("Enter the phone number: ");
    scanf(" %[^\n]", phone);

    // First, check format
    if (!validate_phone(phone, addressbook))
    {
        printf("Invalid phone! Should be 10 digits only.\n");
        printf("Do you want to enter the phone again? (y/n): ");
        char ch;
        scanf(" %c", &ch);

        if (ch == 'y' || ch == 'Y')
            continue;
        else
            return -1;
    }

    // Then, check uniqueness
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        if (strcmp(addressbook->contact_details[i].Mobile_number, phone) == 0)
        {
            printf("Phone number must be unique.\n");
            duplicate = 1;
            break;
        }
    }

    if (duplicate)
    {
        char choice;
        printf("Do you want to enter a different phone number? (y/n): ");
        scanf(" %c", &choice);
        if (choice == 'y' || choice == 'Y')
            continue;
        else
            return -1;
    }

    // Passed both checks
    break;
}


while (1)
{
    int duplicate = 0;
    printf("Enter the email ID: ");
    scanf(" %[^\n]", email);

    // First, check format
    if (!validate_email(email, addressbook))
    {
        printf("Invalid email! Must start with lowercase, not start with digit, and contain '@domain.com'.\n");
        printf("Do you want to enter the email again? (y/n): ");
        char ch;
        scanf(" %c", &ch);

        if (ch == 'y' || ch == 'Y')
            continue;
        else
            return -1;
    }

    // Then, check uniqueness
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        if (strcmp(addressbook->contact_details[i].Mail_ID, email) == 0)
        {
            printf("Email ID must be unique.\n");
            duplicate = 1;
            break;
        }
    }

    if (duplicate)
    {
        char choice;
        printf("Do you want to enter a different email ID? (y/n): ");
        scanf(" %c", &choice);
        if (choice == 'y' || choice == 'Y')
            continue;
        else
            return -1;
    }

    // Passed both checks
    break;
}

    strcpy(addressbook->contact_details[addressbook ->contact_count].Name,name); 
    strcpy(addressbook->contact_details[addressbook ->contact_count].Mobile_number,phone);
    strcpy(addressbook->contact_details[addressbook ->contact_count].Mail_ID,email);
    addressbook ->contact_count++;
    printf("Contact added successfully!!");
    printf("\n");
    return 0;
}
void list_contacts(struct Address_book *addressbook)
{
   
   printf("\n");
   printf("----------------------------\n");

   for(int i=0;i<addressbook->contact_count;i++) // till count
   {
    // Loop through and display all stored contacts in the address book
    printf("contact %d: \n",i+1);
    printf("Name     : %s\n",addressbook->contact_details[i].Name); 
    printf("Phone no : %s\n",addressbook->contact_details[i].Mobile_number);
    printf("Email-Id : %s\n",addressbook->contact_details[i].Mail_ID);
    printf("-----------------------------\n");
   }

   if(addressbook->contact_count == 0) // if count = 0
   {
        printf(" No contact available\n");
        return;
   }

}

int search_contacts(struct Address_book *addressbook)
{
    int found = 0;
    char input[30];
    int option;

    scanf("%d",&option);

    switch (option)
    {
        case 1 :// search by name
        printf("\n");
        printf("Enter the name to search : ");
        scanf(" %[^\n]",input);

        for(int i=0; i<addressbook->contact_count; i++)
        {
            if(strstr(addressbook->contact_details[i].Name,input))
            {
                printf("Contact  : %d\n",i+1);
                printf("Name     : %s\n",addressbook->contact_details[i].Name); 
                printf("Phone no : %s\n",addressbook->contact_details[i].Mobile_number);
                printf("Email-Id : %s\n",addressbook->contact_details[i].Mail_ID);
                found = 1;
                //break;
            }
        }
        break;

        case 2 :// search by phone number
        printf("\n");
        printf("Enter the phone number to search : ");
        scanf(" %[^\n]",input);

        for(int i=0; i<addressbook->contact_count; i++)
        {
            if(strstr(addressbook->contact_details[i].Mobile_number,input))
            {
                printf("Contact is found\n");
                printf("Name     : %s\n",addressbook->contact_details[i].Name); 
                printf("Phone no : %s\n",addressbook->contact_details[i].Mobile_number);
                printf("Email-Id : %s\n",addressbook->contact_details[i].Mail_ID);
                found = 1;
                break;
            }
        }
        break;

        case 3 :// search by email-id
        printf("\n");
        printf("Enter the email to search : ");
        scanf(" %[^\n]",input);

        for(int i=0; i<addressbook->contact_count; i++)
        {
            if(strstr(addressbook->contact_details[i].Mail_ID,input))
            {
                printf("Contact is found\n");
                printf("Name     : %s\n",addressbook->contact_details[i].Name); 
                printf("Phone no : %s\n",addressbook->contact_details[i].Mobile_number);
                printf("Email-Id : %s\n",addressbook->contact_details[i].Mail_ID);
                found = 1;
                break;
            }
        }
        break;

        case 4: // exit
        return 0;

        default:   // if user gave another option
        printf("Invalid option\n");
        return -1;
    }
        if(!found)
        {  // if it is not found
            printf("No contact is found\n");
            return -1;
        }

        return 0;
    
}
void edit_contact(struct Address_book *addressbook)
{
    if (addressbook->contact_count == 0)
    {
        printf("No contacts available to edit.\n");
        return;
    }

    // 1. Display all contacts before editing
    printf("\n--- Contact List ---\n");
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        printf("%d. %s | %s | %s\n",
               i + 1,
               addressbook->contact_details[i].Name,
               addressbook->contact_details[i].Mobile_number,
               addressbook->contact_details[i].Mail_ID);
    }

    // 2. Ask user which contact to edit
    int index_to_edit;
    printf("\nEnter the contact number to edit (1-%d): ", addressbook->contact_count);
    scanf("%d", &index_to_edit);

    if (index_to_edit < 1 || index_to_edit > addressbook->contact_count)
    {
        printf("Invalid contact selection.\n");
        return -1;
    }

    index_to_edit--; // Adjust for 0-based indexing

    // 3. Edit Name
    printf("Enter new name: ");
    while (1)
    {
        scanf(" %[^\n]", addressbook->contact_details[index_to_edit].Name);

        if (!validate_name(addressbook->contact_details[index_to_edit].Name, addressbook))
        {
            printf("Invalid name! Name must contain only alphabets and numbers (not only numbers). Try again: ");
            continue;
        }
        break;
    }

    // 4. Edit Phone with validation + uniqueness
    printf("Enter new mobile number: ");
    while (1)
    {
        scanf(" %[^\n]", addressbook->contact_details[index_to_edit].Mobile_number);

        if (!validate_phone1(addressbook->contact_details[index_to_edit].Mobile_number, addressbook))
        {
            printf("Invalid mobile number! Try again: ");
            continue;
        }

        int duplicate = 0;
        for (int i = 0; i < addressbook->contact_count; i++)
        {
            if (i != index_to_edit &&
                strcmp(addressbook->contact_details[i].Mobile_number,
                       addressbook->contact_details[index_to_edit].Mobile_number) == 0)
            {
                printf("This phone number already exists! Enter a different one: ");
                duplicate = 1;
                break;
            }
        }

        if (duplicate)
            continue;

        break; // valid & unique
    }

    // 5. Edit Email with validation + uniqueness
    printf("Enter new email ID: ");
    while (1)
    {
        scanf(" %[^\n]", addressbook->contact_details[index_to_edit].Mail_ID);

        if (!validate_email1(addressbook->contact_details[index_to_edit].Mail_ID, addressbook))
        {
            printf("Invalid email format! Try again: ");
            continue;
        }

        int duplicate = 0;
        for (int i = 0; i < addressbook->contact_count; i++)
        {
            if (i != index_to_edit &&
                strcmp(addressbook->contact_details[i].Mail_ID,
                       addressbook->contact_details[index_to_edit].Mail_ID) == 0)
            {
                printf("This email already exists! Enter a different one: ");
                duplicate = 1;
                break;
            }
        }

        if (duplicate)
            continue;

        break; // valid & unique
    }

    printf("\nContact updated successfully!\n");
}

int delete_contact(struct Address_book *addressbook)
{
    char input[30];
    int option;
    int index = -1;

    scanf("%d",&option);

    printf("Enter the value to search and delete: ");
    scanf(" %[^\n]", input);

    int match_indices[10];
    int match_count = 0;

    // Find all matches
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        int match = 0;
        switch (option)
        {
            case 1:
                if (strcmp(addressbook->contact_details[i].Name, input) == 0)
                    match = 1;
                break;

            case 2:
                if (strcmp(addressbook->contact_details[i].Mobile_number, input) == 0)
                    match = 1;
                break;

            case 3:
                if (strcmp(addressbook->contact_details[i].Mail_ID, input) == 0)
                    match = 1;
                break;

            default:
                printf("Invalid option\n");
                return -1;
        }

        if (match)
        {
            match_indices[match_count++] = i;
        }
    }

    if (match_count == 0)
    {
        printf("No contact found with the given input.\n");
        return -1;
    }

    // Show all matching contacts
    printf("\n%d matching contact(s) found:\n", match_count);
    for (int i = 0; i < match_count; i++)
    {
        int idx = match_indices[i];
        printf("\nContact %d:\n", i + 1);
        printf("Index    : %d\n", idx);
        printf("Name     : %s\n", addressbook->contact_details[idx].Name);
        printf("Phone No : %s\n", addressbook->contact_details[idx].Mobile_number);
        printf("Email ID : %s\n", addressbook->contact_details[idx].Mail_ID);
    }

    // Ask user which to delete
    int delete_index;
    printf("\nEnter the index of the contact you want to delete: ");
    scanf("%d", &delete_index);

    // Validate user selection
    int valid = 0;
    for (int i = 0; i < match_count; i++)
    {
        if (match_indices[i] == delete_index)
        {
            valid = 1;
            break;
        }
    }

    if (!valid)
    {
        printf("Invalid index selected.\n");
        return -1;
    }

    // Delete the selected contact
    for (int i = delete_index; i < addressbook->contact_count - 1; i++)
    {
        addressbook->contact_details[i] = addressbook->contact_details[i + 1];
    }

    addressbook->contact_count--;

    printf("Contact deleted successfully!\n");
    return 0;
}
int save_contacts(struct Address_book *addressbook)
{
    FILE *fp = fopen("contact.csv","w");
    if(fp == NULL)
    {
        printf("Error: Could not open file for writing.\n");
        return 0;
    }

    // Write the count first
    fprintf(fp, "%d\n",addressbook->contact_count);

    //
    for(int i=0;i<addressbook->contact_count;i++)
    {
        fprintf(fp, "%s,%s,%s\n",addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);
    }

    fclose(fp);
    //printf("Contacts saved successfully to 'contact.txt'\n");
    return 0;
}

int validate_phone(char *phone, struct Address_book *addressbook)
{
    int l = strlen(phone); // finding length
    if (l != 10)
        return 0;

    for (int i = 0; i < 10; i++)
    {
        if (!isdigit(phone[i])) // number should be digit
            return 0;
    }
    return 1;
}
int validate_email(char *email, struct Address_book *addressbook)
{
    if (!strstr(email, "@") || !strstr(email, ".com"))
        return 0;
    if (!islower(email[0])) // must start with lowercase
        return 0;
    if (isdigit(email[0])) // must not start with digit
        return 0;
    
    char *at = strstr(email, "@");
    char *dotcom = strstr(email, ".com");

    if (!at || !dotcom)
        return 0;

    if (at > dotcom) // .com must come after @
        return 0;

    if ((dotcom - at) <= 1) // nothing between @ and .com
        return 0;

    // Check that only one '@'
    int at_count = 0;
    for (int i = 0; email[i] != '\0'; i++)
    {
        if (email[i] == '@')
            at_count++;
    }
    if (at_count != 1)
        return 0;

    // Check that only one ".com"
    int dotcom_count = 0;
    char *ptr = email;
    while ((ptr = strstr(ptr, ".com")) != NULL)
    {
        dotcom_count++;
        ptr += 4; // move past ".com"
    }
    if (dotcom_count != 1)
        return 0;

    return 1;
}
int validate_phone1(char *new_number, struct Address_book *addressbook)
{
    int l = strlen(new_number); // finding length
    if (l != 10)
        return 0;

    for (int i = 0; i < 10; i++)
    {
        if (!isdigit(new_number[i])) // number should be digit
            return 0;
    }
    return 1;
}
int validate_email1(char *new_email, struct Address_book *addressbook)
{
    if (!strstr(new_email, "@") || !strstr(new_email, ".com"))
        return 0;
    if (!islower(new_email[0])) // must start with lowercase
        return 0;
    if (isdigit(new_email[0])) // must not start with digit
        return 0;

    char *at = strstr(new_email, "@");
    char *dotcom = strstr(new_email, ".com");

    if (!at || !dotcom)
        return 0;

    if (at > dotcom) // .com must come after @
        return 0;

    if ((dotcom - at) <= 1) // nothing between @ and .com
        return 0;

    // Check that only one '@'
    int at_count = 0;
    for (int i = 0; new_email[i] != '\0'; i++)
    {
        if (new_email[i] == '@')
            at_count++;
    }
    if (at_count != 1)
        return 0;

    // Check that only one ".com"
    int dotcom_count = 0;
    char *ptr = new_email;
    while ((ptr = strstr(ptr, ".com")) != NULL)
    {
        dotcom_count++;
        ptr += 4; // move past ".com"
    }
    if (dotcom_count != 1)
        return 0;

    return 1;
}
int load_contact(struct Address_book *addressbook)
{
    FILE *fp = fopen("contact.csv", "r");
    if (fp == NULL)
    {
        printf("No saved contact file found. Starting with an empty address book.\n");
        addressbook->contact_count = 0;
        return 0;
    }

    if (fscanf(fp, "%d\n", &addressbook->contact_count) != 1)
    {
        printf("Error reading contact count.\n");
        fclose(fp);
        return -1;
    }

    for (int i = 0; i < addressbook->contact_count; i++)
    {
        fscanf(fp, "%[^,],%[^,],%[^\n]\n",
               addressbook->contact_details[i].Name,
               addressbook->contact_details[i].Mobile_number,
               addressbook->contact_details[i].Mail_ID);
    }

    fclose(fp);
    //printf("Loaded %d contacts from 'contact.txt'\n", addressbook->contact_count);
    return 1;
}
int validate_name(char *name, struct Address_book *addressbook)
{
    int has_alpha = 0;

    // Empty name check
    if (name == NULL || strlen(name) == 0)
        return 0;

    for (int i = 0; name[i] != '\0'; i++)
    {
        // Allow space
        if (name[i] == ' ')
            continue;

        // Must be alphabet or digit
        if (!isalnum((unsigned char)name[i]))
            return 0;

        // Mark if at least one alphabet found
        if (isalpha((unsigned char)name[i]))
            has_alpha = 1;
    }

    // Invalid if no alphabet found
    if (!has_alpha)
        return 0;

    return 1; // Valid
}

