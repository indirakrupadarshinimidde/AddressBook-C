#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "contact.h"

 void initialize(AddressBook *addressBook)
{
    FILE *fp=fopen("contacts.txt","r");
    addressBook->contactCount=0;
    if(fp==NULL)
    {
        return;
    }
    printf("File found");
    while(fscanf(fp," %[^,],%[^,],%[^\n]",addressBook->contacts[addressBook->contactCount].name,
                                            addressBook->contacts[addressBook->contactCount].phone,
                                            addressBook->contacts[addressBook->contactCount].email )!= EOF)
                                            
                                            {

                                                addressBook->contactCount++;
                    
                                            }
        fclose(fp);

}
void listContacts(AddressBook *addressBook)
{
    
    //logic
    printf("------------------------------------------------------------------------\n");
    printf(" SI.NO      Name               phone                email\n ");
    printf("------------------------------------------------------------------------\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf(" %-7d %-20s %-20s %s\n",i+1,addressBook->contacts[i].name,
                                  addressBook->contacts[i].phone,
                                  addressBook->contacts[i].email);
    }

}
void createContact(AddressBook *addressBook)
{
    //add don't create same contact same
    if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address book is full\n");
        return;
    }
    char temp_name[30];
    char temp_phone[15];
    char temp_email[30];
    int flag;

    while(1)
    {
        printf("Enter your name: ");
        scanf(" %[^\n]",temp_name);

        flag = 1;

        if(temp_name[0] == ' ')
        flag=0;
    
    for(int i = 0;temp_name[i] != '\0';i++)
    {
        if(!((temp_name[i] >= 'A' && temp_name[i] <= 'Z')||
             (temp_name[i] >= 'a' && temp_name[i] <= 'z')||
             temp_name[i] == ' '))
        {
            flag = 0;
            break;
        }
        if(temp_name[i] == ' ' && temp_name[i + 1] == ' ')
        {
            flag = 0;
            break;
        }
    }
       if(flag)
    {
        break;
    }
   printf("\033[38;5;208mInvalid Input.... Try Again\n\033[0m\n");
}

   while(1)
   {
    printf("Enter your number: ");
    scanf(" %s",temp_phone);
     flag = 1;

    if(strlen(temp_phone) != 10)
    {
        flag=0;
    }
    for(int i = 0;temp_phone[i] != '\0' ;i++)
    {
        if(!(temp_phone[i] >= '0' && temp_phone[i] <= '9'))
        {
            flag  = 0;
            break;
        }
    }
    if(flag)
    {
        break;
    }
    printf("\033[38;5;208mInvalid Input.... Try Again\033[0m\n");
   }

    while(1)
    {
        printf("Enter your email: ");
        scanf(" %[^\n]",temp_email);

        if (strstr(temp_email, "@") != NULL &&
            strstr(temp_email, ".com") != NULL)
            break;
        
        printf("\033[38;5;208mInvalid Input.... Try Again\033[0m\n");
    }
   
    strcpy(addressBook->contacts[addressBook->contactCount].name, temp_name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, temp_phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, temp_email);

    addressBook->contactCount++;

    printf("\033[0;32mContact Saved successfully...\033[0m\n");
}


void searchContact(AddressBook *addressBook)
{
    if (addressBook->contactCount >= MAX_CONTACTS)
   printf("enter the user choice:\n");

   printf("1.enter name to search:\n");
   printf("2.enter phn number to search: \n");
   printf("3.enter email to search: \n");
     int choice;
     scanf("%d",&choice);
     
     
     int flag;
   switch(choice){
   case 1: char search_name[20];
           printf("enter the lettet to search:");
           scanf("%s",search_name);
     flag=1;
     for(int i=0;i<addressBook->contactCount;i++)
     {
        if(strstr(addressBook->contacts[i].name,search_name) != NULL)   
        {
            flag=0;
              printf("%-20s %-20s %s\n",addressBook->contacts[i].name,
                                  addressBook->contacts[i].phone,
                                  addressBook->contacts[i].email);
        }
    }
        if(flag==1)
        {
            printf("\033[1;31mInvalid Input\033[0m\n");
            return;
        }
     
             break;
     case 2:
     char search_phone[11];
     printf("enter the number to search:");
     scanf("%s",search_phone);
     flag = 0;
     for(int i=0;i<addressBook->contactCount;i++)
     {
        if(strstr(addressBook->contacts[i].phone,search_phone) != NULL)   
        {
            flag=1;
              printf(" %-20s %-20s %s\n",addressBook->contacts[i].name,
                                  addressBook->contacts[i].phone,
                                  addressBook->contacts[i].email);
        }
    }
        if(flag==0)
        {
            printf("\033[1;31mInvalid Input\033[0m\n");
            return;
        }
    
    break;
    
    case 3:
     char search_email[30];
     printf("enter the lettet to search:");
     scanf("%s",search_email);
     flag=0;
     for(int i=0;i<addressBook->contactCount;i++)
     {
        if(strstr(addressBook->contacts[i].email,search_email) != NULL)   
        {
            flag=1;
              printf(" %-20s %-20s %s\n",addressBook->contacts[i].name,
                                  addressBook->contacts[i].phone,
                                  addressBook->contacts[i].email);
        }
    }
        if(flag==0)
        {
           printf("\033[1;31mInvalid Input\033[0m\n");
          return;
        }
    
    break;
   }
}
        
    /*
    1.ask user based on wt to search
       i.name
       ii.phn
       iii.mail
    2.read optiion
    3.switch option
         case 1://search based on name
         {
          i.read name
          ii.run a loop from 0 to contactcount-1
          {
           a.fetch addressBook->contacts.name[i]
           b.strstr(find substring name is found)
            ->if found print contact(that chacter and related entire details related to that contact)
            ->if not go to step(b)

            }
         }
            case2://search based on phn num
            {
            
            follow same steps
                }
            case3://search based on email
            {
            follow same steps
            }
    */
void editContact(AddressBook *addressBook)
{
    char search_name[30];
    char phone[15];
    char email[30];
    int index=0;
    int found=0;
    int chances=0;

    for(chances=0;chances<3;chances++)
    {
        printf("enter name to edit: ");
        scanf(" %[^\n]",search_name);

        for(int j=0;j<addressBook->contactCount;j++)
        {
            if(strstr(addressBook->contacts[j].name,search_name)!=NULL)
            {
               index=j;
               found=1;
               printf("\033[1;32mcontact found successfully\n\033[0m");
               printf("%-20s %-20s %s\n",
                      addressBook->contacts[j].name,
                      addressBook->contacts[j].phone,
                      addressBook->contacts[j].email);
               break;
            }
        }

        if(found)
        {
            break;
        }

        printf("\033[38;5;208msorry name is not found.Please try again\n\033[0m");
    }

    if(!found)
    {
        printf("\033[1;31mattempts exceeded. Contact not found!\n\033[0m");
    }

    for(int i=0;i<3;i++)
    {
        printf("enter new name: ");
        scanf(" %[^\n]",search_name);

        if(search_name[0] !=' ')
        {
            strcpy(addressBook->contacts[index].name,search_name);
            break;
        }
        printf("\033[1;31minvalid name\n\033[0m");
    }

    for(int i=0;i<3;i++)
    {
        printf("enter new phn num: ");
        scanf(" %[^\n]",phone);

        if(strlen(phone) == 10)
        {
            strcpy(addressBook->contacts[index].phone,phone);
            printf("\033[1;32mPhone number saved: %s\n\033[0m", phone);
            break;
        }
        printf("\033[1;31minvalid phn number\n\033[0m");
    }

    for(int i=0;i<3;i++)
    {
        printf("enter new email: ");
        scanf(" %[^\n]",email);

        if(strstr(email,"@")&&strstr(email,".com"))
        {
            strcpy(addressBook->contacts[index].email,email);
            printf("\033[1;32mEmail saved: %s\n\033[0m", email);
            break;
        }
        printf("\033[1;31minvalid email\n\033[0m");
    }

    printf("\033[1;35mcontact details are updated successfully....\n\033[0m");
}
/*
1.read the name
2.find name is prsnt or not
->no(goto step 1(3chances))
->yes 
//edit
      i.read name->validate(3 chances)
      ii.read phn->validate(3 chances)
      iii.read mail->validate(3 chances)
      iv.check that input already exist or not
      ->if yes->stop
      ->if no-> use strcpy() to copy to addressbook
*/
void deleteContact(AddressBook *addressBook)
{
   char search_name[35];
   int chances=3;
   int index;
   int found=0;

    for(int i=0;i<chances;i++ )
    {
         found=0;
      printf("enter name to delete: ");
      scanf(" %[^\n]",search_name);

      for(int j=0;j<addressBook->contactCount;j++)
      {
        if(strcmp(addressBook->contacts[j].name,search_name)==0)
        {
            found=1;
            index=j;
            break;

        }
      }
      if(found)
      break;
     printf("\033[38;5;208mSorry, name is not found!\nTry again\n\033[0m");
    }
    if(found)
    {
        for(int k=index;k<addressBook->contactCount-1;k++)
        {
            strcpy(addressBook->contacts[k].name,
                       addressBook->contacts[k+1].name);
             strcpy(addressBook->contacts[k].phone,
                       addressBook->contacts[k+1].phone);
            strcpy(addressBook->contacts[k].email,
                       addressBook->contacts[k+1].email);
        }
        addressBook->contactCount--;
        printf("\033[1;32mcontact deleted successfully...\n\033[0m");
    }
    else
    {
        printf("\033[1;31mdelete failed after 3 attempts\n\033[0m");
    }
}
    /*
    1.read name
    2.find entered is prsnt?
    no->3chances
    yes->
    run j loop from i(index where contact to dlt is prsnt) to contactcount-1
    {
    strcpy(addressbook->contacts[j].name,contats[j+1].name)
    }
    decrement contactcount;
    
    
}*/
void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp=fopen("contacts.txt","w");
    if(fp==NULL)
    {
        printf("Sorry!");
        return;
    }
    

    for(int i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fp,"%s,%s,%s\n",
                                addressBook->contacts[i].name,
                                addressBook->contacts[i].phone,
                                addressBook->contacts[i].email);
        }
        fclose(fp);

        printf("\033[1;35mAll your contacts saved to contact.txt file successfully...\n\033[0m");
    }

    /*
    1.open contact.txt write mode(completely make it empty)
    2.run a loop contactcount first
    {
    i.read name from addressbook,write it to file
    ii.write','
    iii.read phone,write it to file
    iv. write ","
    v.read email and write it to file
    vi.write\n  
     }
    3.close file
    4.stop
*/
