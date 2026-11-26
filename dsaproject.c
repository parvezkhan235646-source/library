#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
struct Book{
    int bookid;
    char bookname[30];
    int isIssued;
    struct Book *next;
};
struct Issue{
    int bookid;
    char studentname[30];
    int issueday;
    int returnday;
    int isreturned;
    float fine;
    struct Issue *next;
};
//------------------------------------------------------------------------
void addbook(struct Book **head){
	struct Book *newnode=(struct Book*)malloc(sizeof(struct Book));
	if(newnode==NULL){
		printf("Memory is not allocated!");
		return;
	}
	printf("\n-----Enter Book Detail-----\n");
	printf("Enter BookId:");
	scanf("%d",&newnode->bookid);
	getchar();
	struct Book *temp=*head;
	while(temp!=NULL){
		if(temp->bookid==newnode->bookid){
			printf("Id already exists!");
			return;
		}
		temp=temp->next;
	}
	
	printf("Enter Book Name:");
	fgets(newnode->bookname,sizeof(newnode->bookname),stdin);
	newnode->isIssued=0;
	temp=*head;
	if(*head==NULL){
		*head=newnode;
		newnode->next=NULL;
		return;
	}
	while(temp->next!=NULL){
		temp=temp->next;
	}
	
	temp->next=newnode;
	newnode->next=NULL;
}
//----------------------------------------------------------
void display(struct Book *head){
	if(head==NULL){
		printf("No Book is available!");
		return;
	}
	struct Book *temp=head;
	while(temp!=NULL){
		printf("Book Id:%d",temp->bookid);
		printf("\nBook Name:%s",temp->bookname);
		if(temp->isIssued==0){
			printf("\nBook Available");
		}
		else{
			printf("\nIssued");
		}
		printf("\n-----------------------\n");
		temp=temp->next;
	}
}
//--------------------------------------------------------
void searchbook(struct Book*head){
	int book_id;
	printf("Enter Book Id to search:");
	scanf("%d",&book_id);
	struct Book*temp=head;
	while(temp!=NULL){
		if(temp->bookid==book_id){
				printf("\nBook is found:");
				printf("Book Id:%d",temp->bookid);
				printf("\nBook Name:%s",temp->bookname);
				if(temp->isIssued==0){
				printf("\nAvailable");
				}
				else{
				printf("\nIssued");
				}
				return;	
		}
		temp=temp->next;
	}
	printf("Book is not found!");
}
//-------------------------------------------------------
void sortbook(struct Book*head){
	if(head==NULL) return;
	struct Book *temp=head;
	struct Book *temp2;
	int swap;
	char arr[30];
	bool swapped=false;


	while(temp->next!=NULL){
		swapped=false;
		temp2=head;
		while(temp2->next!=NULL){
			if(temp2->bookid>temp2->next->bookid){
				strcpy(arr, temp2->bookname);
				strcpy(temp2->bookname, temp2->next->bookname);
				strcpy(temp2->next->bookname, arr);
				swap=temp2->bookid;
				temp2->bookid=temp2->next->bookid;
				temp2->next->bookid=swap;
				swap=temp2->isIssued;
				temp2->isIssued=temp2->next->isIssued;
				temp2->next->isIssued=swap;
				swapped=true;
				
			}
			temp2=temp2->next;
			
		}
		if(swapped==false) return;
		temp=temp->next;
		
	}
}
//----------------------------------------------------------------
void issuebook(struct Book*bookhead,struct Issue**head){
	int book_id;
	printf("Enter Book Id:");
	scanf("%d",&book_id);
	struct Book*temp=bookhead;
	while(temp!=NULL){
		if(temp->bookid==book_id){
				printf("\nBook is found:");
				printf("\nBook Id:%d",temp->bookid);
				printf("\nBook Name:%s",temp->bookname);
				if(temp->isIssued==0){
				printf("\nAvailable:");
				struct Issue *newnode=(struct Issue*)malloc(sizeof(struct Issue));
				if(newnode==NULL){
					printf("Memory is not allocated!");
					return;
				} 
				newnode->bookid=book_id;
				getchar();
				printf("\nEnter name of student:");
				fgets(newnode->studentname,sizeof(newnode->studentname),stdin);
				printf("Enter issue day:");
				scanf("%d",&newnode->issueday);
				newnode->fine=0;
				newnode->returnday=0;
				newnode->isreturned=0;
				temp->isIssued=1;
				newnode->next=NULL;
				if(*head==NULL){
					*head=newnode;
				}
				else{
					struct Issue*temp2=*head;
					while(temp2->next!=NULL){
						temp2=temp2->next;
					}
					temp2->next=newnode;
				}
				}
				else{
				printf("\nBook is not available!");
				}
				return;	
		}
		temp=temp->next;
	}
	printf("Book is not found!");
}	
//---------------------------------------------------------------
void returnbook(struct Issue *head,struct Book*head2){
	int book_id;
	printf("Enter Book id:");
	scanf("%d",&book_id);
	struct Issue *temp=head;
	while(temp!=NULL){
		if(book_id==temp->bookid){
			if(temp->isreturned==1){
				printf("Book Already returned!");
				return;
			}
			printf("Enter Returnday:");
			scanf("%d",&temp->returnday);
			
			int days=temp->returnday-temp->issueday;
			if(days>7){
				temp->fine=(days-7)*5;
				printf("\nFine:temp->fine");
			}
			else{
				printf("\nFine:temp->fine");
				temp->fine=0;
			}
			temp->isreturned=1;	
			break;
		}
		temp=temp->next;
	}
	if(temp==NULL){
		printf("Record Not Found!");
		return;  
	}
	struct Book*temp2=head2;
	while(temp2!=NULL){
		if(book_id==temp2->bookid){
			temp2->isIssued=0;
			break;
		}
		temp2=temp2->next;
	}
}
//-----------------------------------------------------------
void issuedisplay(struct Issue*head){
	if(head==NULL) {
		printf("NO record found!");
		return;
	}
	struct Issue*temp=head;
	while(temp!=NULL){
		printf("Book Id:%d",temp->bookid);
		printf("\nStudent Name:%s",temp->studentname);
		printf("\nIssue Day:%d",temp->issueday);
		printf("\nReturn Day:%d",temp->returnday);
		printf("\nFine:%.2f",temp->fine);
		if(temp->isreturned==1)
    		printf("\nReturn Status: Returned");
		else
    		printf("\nReturn Status: Not Returned");
		printf("\n---------------------------");
		temp=temp->next;
	}
}
//------------------------------------------------
int main(){
	int choice;
	struct Book *bookHead = NULL;
	struct Issue *issueHead = NULL;
	while(true){
		printf("\n====================\n");
		printf("\n1.Add book");
		printf("\n2.Display");
		printf("\n3.Search Book");
		printf("\n4.Sort Books");
		printf("\n5.Issue Book");
		printf("\n6.Return Book");
		printf("\n7.Display Issued Books");
		printf("\n8.Exit");
		printf("\n====================\n");
		printf("\nEnter choice:");
		scanf("%d",&choice);
		switch(choice){
			case 1:
				addbook(&bookHead);
				break;
			case 2:
				display(bookHead);
				break;
			case 3:
				searchbook(bookHead);
				break;
			case 4:
				sortbook(bookHead);
				break;
			case 5:
				issuebook(bookHead,&issueHead);
				break;
			case 6:
				returnbook(issueHead,bookHead);
				break;
			case 7:
				issuedisplay(issueHead);
				break;
			case 8:
				exit(0);
				break;
			default:
				printf("Wrong choice");
		}
	}
	return 0;
}

