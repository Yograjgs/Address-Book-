#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include<ctype.h>
char validate_name(char *name,AddressBook *addressBook);
int validate_mobile(char *phone,AddressBook *addressBook);
char validate_mail_id(char *email,AddressBook *addressBook);
int search_by_name(AddressBook *addressBook, char *name);
int search_by_phone_no(AddressBook *addressBook, char *phone);
int search_by_mail(AddressBook *addressBook, char *email);
void delete_contact_name(AddressBook *addressBook, char *name);
void delete_contact_phone(AddressBook *addressBook, char *phone);
void delete_contact_mail(AddressBook *addressBook, char *email);
void sort_name(AddressBook *addressBook);
void sort_phone(AddressBook *addressBook);
void sort_mail(AddressBook *addressBook);
void list_contacts(AddressBook *addressBook);
void edit_name(AddressBook *addressBook);
void edit_phone(AddressBook *addressBook);
void edit_email(AddressBook *addressBook);
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    switch(sortCriteria)
    {
        case 1:
            sort_name(addressBook);
            break;
        case 2:
            sort_phone(addressBook);
            break;
        case 3:
            sort_mail(addressBook);
            break;
        case 4:
            list_contacts(addressBook);
            break;
        default:
            printf("Enter a valid number in list contact\n");
    }
}
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); 
    exit(0);// optional, explained below
    // exit(EXIT_SUCCESS);              // optional, explained below
}

void createContact(AddressBook *addressBook)
{
    int valid;
    char name[50];
    char email[50];
    char phone[50];
	do
    {
        printf("Enter the name: ");
        scanf(" %[^\n]",name);
        valid = validate_name(name,addressBook);
    } while (!valid);
    do
    {
        printf("Enter the number: ");
        scanf(" %[^\n]",phone);
        valid = validate_mobile(phone,addressBook);
    } while (!valid);
    do
    {
        printf("Enter the mail id: ");
        scanf(" %[^\n]",email);
        valid = validate_mail_id(email,addressBook);
    } while (!valid);
    strcpy(addressBook->contacts[addressBook->contactCount].name, name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, email);

    addressBook->contactCount++;
    printf("Contact added successfully!\n");
}
void searchContact(AddressBook *addressBook)
{
    int choice;
    printf("Select the choice to search\n");
    printf("1. Name\n2. Phone number\n3. Mail ID\n4. Exit search\n");
    printf("Enter the choice: ");
    if (scanf("%d", &choice) != 1)
    {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n'); 

    switch (choice)
    {
        case 1:
        {
            char s_name[50];
            printf("Enter the name to search: ");
            scanf("%[^\n]", s_name);
            while (getchar() != '\n');
            search_by_name(addressBook, s_name);
            break;
        }

        case 2:
        {
            char s_phone[50];
            printf("Enter the phone number to search: ");
            scanf("%[^\n]", s_phone);
            while (getchar() != '\n');
            search_by_phone_no(addressBook, s_phone);
            break;
        }

        case 3:
        {
            char s_mail[50];
            printf("Enter the email ID to search: ");
            scanf("%[^\n]", s_mail);
            while (getchar() != '\n');
            search_by_mail(addressBook, s_mail);
            break;
        }

        case 4:
            printf("Exiting search...\n");
            break;

        default:
            printf("Enter a valid number to search.\n");
    }
}
void editContact(AddressBook *addressBook)
{
	int choice;
    printf("Select the choice to edit\n");
    printf("1.name\n2.phone\n3.email\n");
    scanf("%d",&choice);
    switch(choice)
    {
        case 1:
            edit_name(addressBook);
            break;
        case 2:
            edit_phone(addressBook);
            break;
        case 3:
            edit_email(addressBook);
            break;
        default:
            printf("Enter a valid choice to edit the contact\n");
    }
}

void deleteContact(AddressBook *addressBook)
{
    int choice;
    while (1)
    {
        printf("\nEnter the choice to delete:\n");
        printf("1. Name\n2. Phone No\n3. Mail ID\n4. Exit\n");
        printf("Enter the choice: ");
        
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); 
            continue;
        }
        while (getchar() != '\n'); 

        switch (choice)
        {
            case 1:
            {
                char d_name[50];
                printf("Enter the name to delete: ");
                scanf(" %[^\n]", d_name);
                delete_contact_name(addressBook, d_name);
                break;
            }
            case 2:
            {
                char d_phone[50];
                printf("Enter the phone no to delete: ");
                scanf(" %[^\n]", d_phone);
                delete_contact_phone(addressBook, d_phone);
                break;
            }
            case 3:
            {
                char d_mail[50];
                printf("Enter the mail id to delete: ");
                scanf(" %[^\n]", d_mail);
                delete_contact_mail(addressBook, d_mail);
                break;
            }
            case 4:
                printf("Exiting delete menu...\n");
                return; 
            default:
                printf("Enter a valid number (1-4)\n");
        }
    }
}
char validate_name(char *name,AddressBook *addressBook)
{
    int alpha_count=0;
    int len=strlen(name);
    for (int i = 0; i < len && alpha_count < 3; i++)
    {
        if (isalpha(name[i]))
            alpha_count++;
    }
    if (alpha_count < 3)
    {
        printf("ERROR: Name must have at least 3 alphabet characters\n");
        return 0;
    }
    for(int i=0;i<len;i++)
    {
        if(!(isalpha(name[i]) || name[i]==' ' || name[i]=='.'))
        {
            printf("ERROR : name should be isalpha, space, or dot only\n");
            return 0;
        }
    }
    for(int j=0;j<addressBook->contactCount;j++)
    {
        if(strcmp(addressBook->contacts[j].name,name)==0)
        {
            printf("ERROR : This name already there in the list Give me another name\n");
            return 0;
        }
    }
    return 1;
}
int validate_mobile(char *phone,AddressBook *addressBook)
{
    int len=strlen(phone);
    if(len!=10)
    {
        printf("ERROR : number should be 10 digits \n");
        return 0;
    }
    for(int i=0;i<len;i++)
    {
        if(!isdigit(phone[i]))
        {
            printf("ERROR : name should be digits only\n");
            return 0;
        }
    }
    for(int j=0;j<addressBook->contactCount;j++)
    {
        if(strcmp(addressBook->contacts[j].phone,phone)==0)
        {
            printf("ERROR : This name already there in the list Give me another number\n");
            return 0;
        }
    }
    return 1;
}
char validate_mail_id(char *email,AddressBook *addressBook)
{
    int len=strlen(email);
    for(int i=0;i<len-10;i++)
    {
        if(!(isalnum(email[i]) || email[i]=='@'))
        {
            printf("ERROR : name should be isalnum\n");
            return 0;
        }
    }
    if(len < 10 || strcmp(&email[len-10], "@gmail.com") != 0) {
        printf("ERROR : Email must end with @gmail.com\n");
        return 0;
    }
    for(int j=0;j<addressBook->contactCount;j++)
    {
        if(strcmp(addressBook->contacts[j].email,email)==0)
        {
            printf("ERROR : This mail already there in the list Give me another mail id\n");
            return 0;
        }
    }
    return 1;    
}
int search_by_name(AddressBook *addressBook, char *name)
{
    int count=0;
    int index;
    printf("|-----------------|---------------------|---------------------------|\n");
    printf("|     Name        |   Phone number      |      Mail ID              |\n");
    printf("|-----------------|---------------------|---------------------------|\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(name,addressBook->contacts[i].name)==0)
        {
            printf("| %-15s | %-19s | %-25s |\n",
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
            printf("|-----------------|---------------------|---------------------------|\n");
            count++;
            index=i;
        }
    }
    if(count==1)
    {
        return index;
    }
    else if(count==0)
    {
        printf("ERROR : Entered name to search is not found in the contact list\n");
        return -1;
    }
    else if(count>1)
    {
        printf("There are so many names matched in contact\n");
        printf("So,you can try with phone number\n");
        char s_phone[50];
        printf("Please enter phone number to refine search: ");
        scanf(" %[^\n]", s_phone);
        index=search_by_phone_no(addressBook,s_phone);
        return index;
    }
    return -1;
}
int search_by_phone_no(AddressBook *addressBook, char *phone)
{
    int found=0;
    printf("|-----------------|---------------------|---------------------------|\n");
    printf("|     Name        |   Phone number      |      Mail ID              |\n");
    printf("|-----------------|---------------------|---------------------------|\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(phone,addressBook->contacts[i].phone)==0)
        {
            printf("| %-15s | %-19s | %-25s |\n",
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
            printf("|-----------------|---------------------|---------------------------|\n");
            found=1;
            return i;
        }
    }
    if(!found)
    {
        printf("ERROR : Entered phone number to search is not found in the contact list\n");
        return -1;
    }
    return -1;
}
int search_by_mail(AddressBook *addressBook, char *email)
{
    int found=0;
    printf("|-----------------|---------------------|---------------------------|\n");
    printf("|     Name        |   Phone number      |      Mail ID              |\n");
    printf("|-----------------|---------------------|---------------------------|\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(email,addressBook->contacts[i].email)==0)
        {
            printf("| %-15s | %-19s | %-25s |\n",
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
            printf("|-----------------|---------------------|---------------------------|\n");
            found=1;
            return i;
        }
    }
    if(!found)
    {
        printf("ERROE : Entered mail_id to search is not present in the contact list\n");
        return -1;
    }
    return -1;
}
void delete_contact_name(AddressBook *addressBook, char *name) {
    int index = -1;
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("ERROR : Contact not found to delete\n");
        return;
    }
    for (int i = index; i < addressBook->contactCount - 1; i++) {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    addressBook->contactCount--;
    printf("Contact '%s' deleted successfully.\n", name);
}
void delete_contact_phone(AddressBook *addressBook, char *phone) {
    int index = -1;
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].phone,phone) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("ERROR : Contact not found to delete\n");
        return;
    }
    for (int i = index; i < addressBook->contactCount - 1; i++) {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    addressBook->contactCount--;
    printf("Contact '%s' deleted successfully.\n",phone);
}
void delete_contact_mail(AddressBook *addressBook, char *email) {
    int index = -1;
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].email,email) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("ERROR : Contact not found to delete\n");
        return;
    }
    for (int i = index; i < addressBook->contactCount - 1; i++) {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    addressBook->contactCount--;
    printf("Contact '%s' deleted successfully.\n",email);
}
void sort_name(AddressBook *addressBook)
{
    printf("|-----------------|---------------------|---------------------------|\n");
    printf("|     Name        |   Phone number      |      Mail ID              |\n");
    printf("|-----------------|---------------------|---------------------------|\n");
    for(int i=0;i<addressBook->contactCount-1;i++)
    {
        for(int j=0;j<addressBook->contactCount-i-1;j++)
        {
            if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)
            {
                Contact temp=addressBook->contacts[j];
                addressBook->contacts[j]=addressBook->contacts[j+1];
                addressBook->contacts[j+1]=temp;
            }
        }
    }
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("| %-15s | %-19s | %-25s |\n",
           addressBook->contacts[i].name,
           addressBook->contacts[i].phone,
           addressBook->contacts[i].email);
    }
    printf("|-----------------|---------------------|---------------------------|\n");
}
void sort_phone(AddressBook *addressBook)
{
    printf("|-----------------|---------------------|---------------------------|\n");
    printf("|     Name        |   Phone number      |      Mail ID              |\n");
    printf("|-----------------|---------------------|---------------------------|\n");
    for(int i=0;i<addressBook->contactCount-1;i++)
    {
        for(int j=0;j<addressBook->contactCount-i-1;j++)
        {
            if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone)>0)
            {
                Contact temp=addressBook->contacts[j];
                addressBook->contacts[j]=addressBook->contacts[j+1];
                addressBook->contacts[j+1]=temp;
            }
        }
    }
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("| %-15s | %-19s | %-25s |\n",
           addressBook->contacts[i].name,
           addressBook->contacts[i].phone,
           addressBook->contacts[i].email);
    }
    printf("|-----------------|---------------------|---------------------------|\n");
}
void sort_mail(AddressBook *addressBook)
{
    printf("|-----------------|---------------------|---------------------------|\n");
    printf("|     Name        |   Phone number      |      Mail ID              |\n");
    printf("|-----------------|---------------------|---------------------------|\n");
    for(int i=0;i<addressBook->contactCount-1;i++)
    {
        for(int j=0;j<addressBook->contactCount-i-1;j++)
        {
            if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email)>0)
            {
                Contact temp=addressBook->contacts[j];
                addressBook->contacts[j]=addressBook->contacts[j+1];
                addressBook->contacts[j+1]=temp;
            }
        }
    }
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("| %-15s | %-19s | %-25s |\n",
           addressBook->contacts[i].name,
           addressBook->contacts[i].phone,
           addressBook->contacts[i].email);
    }
    printf("|-----------------|---------------------|---------------------------|\n");
}
void list_contacts(AddressBook *addressBook){
printf("|-----------------|---------------------|---------------------------|\n");
printf("|     Name        |   Phone number      |      Mail ID              |\n");
printf("|-----------------|---------------------|---------------------------|\n");

for (int i = 0; i < addressBook->contactCount; i++)
{
    printf("| %-15s | %-19s | %-25s |\n",
           addressBook->contacts[i].name,
           addressBook->contacts[i].phone,
           addressBook->contacts[i].email);
}

printf("|-----------------|---------------------|---------------------------|\n");
}

void edit_name(AddressBook *addressBook)
{
    char e_name[50];
    printf("Enter the name to edit :");
    scanf(" %[^\n]",e_name);
    char e1_name[50];
    printf("Enter the name to replace :");
    scanf(" %[^\n]",e1_name);
    int found=0;
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].name,e_name)==0)
        {
            strcpy(addressBook->contacts[i].name,e1_name);
            found=1;
        }
    }
    if(!found)
    {
        printf("ERROR : You entered name to edit is not found in the contact list\n");
    }
}
void edit_phone(AddressBook *addressBook)
{
    char e_phone[50];
    printf("Enter the phone_no to edit :");
    scanf(" %[^\n]",e_phone);
    char e1_phone[50];
    printf("Enter the phone no to replace :");
    scanf(" %[^\n]",e1_phone);
    int found=0;
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,e_phone)==0)
        {
            strcpy(addressBook->contacts[i].phone,e1_phone);
            found=1;
        }
    }
    if(!found)
    {
        printf("ERROR : You entered phone no to edit is not found in the contact list\n");
    }
}
void edit_email(AddressBook *addressBook)
{
    char e_email[50];
    printf("Enter the mail id to edit :");
    scanf(" %[^\n]",e_email);
    char e1_email[50];
    printf("Enter the mail id to replace :");
    scanf(" %[^\n]",e1_email);
    int found=0;
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,e_email)==0)
        {
            strcpy(addressBook->contacts[i].email,e1_email);
            found=1;
        }
    }
    if(!found)
    {
        printf("ERROR : You enterd mail id to edit is not found in the contact list\n");
    }
}