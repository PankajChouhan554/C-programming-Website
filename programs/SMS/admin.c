#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<conio.h>
#include<math.h>
#define FILENAME "SMS.txt"
#define TEMPFN "TEMPSMS.txt"
#define MARKSFNAME "SMS_Marks.txt"
#define RECFILE "SMS_REC.dat"
struct MARKS
{
    char S_ID[15];
    int s1, s2, s3, s4, s5, s6;
}M;
struct STUDENT
{
    char S_ID[15];
    char S_NAME[25];
    char S_FNAME[25];
    char S_DEPT[15];
    char S_SEM[15];
    char S_CITY[15];
    char S_EMAIL[25];
    char S_PNO[15];
}S;
char sub[6][50]={"Computer Architecture -- ","English Communication -- ",
"C Programming -- ","Operating System -- ","Lab : C Programming -- ",
"Lab : Linux Programming -- "};
void addStudent();
int autoID();
void addMarks();
void showStudentDetails();
void searchStudentDetail();
void modifyStudentInfo();
void main()
{
    char c;
    system("cls");
    printf("Student Management System\n\n");
    printf("1. Add Student\n");
    printf("2. Show Student\n");
    printf("3. Add Marks\n");
    printf("4. Show Marks Details\n");
    printf("5. Search Student Detail\n");
    printf("6. Modify Student Detail\n");
    c = getch();
    if ( c == '1'){
        addStudent();
    }
    else if ( c == '2'){
        showStudentDetails();
    }
    else if ( c == '3'){
        addMarks();
    }
    else if ( c == '4'){
        showMarksDetails();
    }
    else if ( c == '5'){
        searchStudentDetail();
    }
    else if ( c == '6'){
        modifyStudentInfo();
    }
    printf("\n\nDo you want to continue.. Press 1 else any key..");
    c = getch();
    if ( c == '1')
        main();
}
FILE *fp,*fp1;
int autoID()
{
    int rec_no, m = 0, m1=0;
    fp1 = fopen(RECFILE,"r");
    if ( fp1 == NULL){
        rec_no = 1001;
        fclose(fp1);
        return rec_no;
    }
    while(fread(&m,sizeof(m),1,fp1)){
        if ( m > m1)
            m1 = m;
    }
    rec_no = m1 + 1;
    fclose(fp1);
    return rec_no;
}
void addStudent()
{
    char c;
    int tempID = autoID();
    system("cls");
    printf("Add Student Module\n\n");
    printf("Enter Details -- \n\n");
    fflush(stdin);
    printf("Student Name -- ");
    gets(S.S_NAME);
    fflush(stdin);
    printf("Student Father Name -- ");
    gets(S.S_FNAME);
    fflush(stdin);
    printf("Choose Department\n");
    printf("1. BCA\n");
    TOP:
    c = getch();
    itoa(tempID,S.S_ID,10);
    if(c == '1'){
        strcpy(S.S_DEPT,"BCA");
        strcat(S.S_ID,"IT2026");
    }
    else
        goto TOP;
    printf("Student Department -- %s\n",S.S_DEPT);
    fflush(stdin);
    printf("Student Semester -- ");
    gets(S.S_SEM);
    fflush(stdin);
    printf("Student City -- ");
    gets(S.S_CITY);
    fflush(stdin);
    printf("Student EMail -- ");
    gets(S.S_EMAIL);
    fflush(stdin);
    printf("Student Phone No -- ");
    gets(S.S_PNO);
    fflush(stdin);
    printf("Student ID -- %s\n",S.S_ID);
    fp = fopen(FILENAME,"a+");
    fwrite(&S,sizeof(S),1,fp);
    fp1 = fopen(RECFILE,"a+");
    fwrite(&tempID,sizeof(tempID),1,fp1);
    fclose(fp1);
    printf("\n\nData Successfully Inserted\n");

    fclose(fp);
}



void addMarks()
{
    char sid[10],c;
    int cnt = 0;
    system("cls");
    printf("Add Student Marks Module\n\n");
    fflush(stdin);
    printf("Enter Student Roll No -- ");
    scanf("%[^\n]s",&sid);
    strupr(sid);
    fflush(stdin);
    fp1 = fopen(MARKSFNAME,"r");
    if(fp1 == NULL){
        fp1 = fopen(MARKSFNAME,"w");
        fclose(fp1);
    }
    while(fread(&M, sizeof(M),1,fp1)){
        if(strcmpi(sid,M.S_ID)== 0){
            printf("\n\nMarks Already Inserted.. \n\n");
            fclose(fp1);
            return 0;
        }
    }
    fclose(fp1);
    fp = fopen(FILENAME,"r");
    if(fp == NULL){
        printf("\n\nFile Not Exists .. \n\n");
        return 0;
    }
    while(fread(&S,sizeof(S),1,fp)){
        if(strcmpi(sid,S.S_ID)== 0){
            strcpy(M.S_ID,S.S_ID);
            printf("Student ID -- %s\n",M.S_ID);
            printf("Enter Marks (Between 0 to 100) -- \n\n");
            fflush(stdout);
            printf("%s",sub[0]);
            scanf("%d",&M.s1);
            fflush(stdout);
            printf("%s",sub[1]);
            scanf("%d",&M.s2);
            fflush(stdin);
            printf("%s",sub[2]);
            scanf("%d",&M.s3);
            fflush(stdin);
            printf("%s",sub[3]);
            scanf("%d",&M.s4);
            fflush(stdin);
            printf("%s",sub[4]);
            scanf("%d",&M.s5);
            fflush(stdin);
            printf("%s",sub[5]);
            scanf("%d",&M.s6);
            fflush(stdin);
            printf("\nDo You Want to Save Record.. Press 1 else any key..");
            c = getch();
            cnt++;
            if (c == '1'){
                fp1 = fopen(MARKSFNAME,"a+");
                fwrite(&M,sizeof(M),1,fp1);
                printf("\nMarks Successfully Inserted..\n\n");
                fclose(fp1);
                break;
            }
            else{
                printf("\nOperation Cancelled..\n\n");
                break;
            }
        }
    }
    if ( cnt == 0){
        printf("\n\nRecord Not Found...\n\n");
    }
    fclose(fp);
}


void showStudentDetails()
{
    char c;
    system("cls");
    printf("Show Students Record Module\n\n");
    fp = fopen(FILENAME,"r");
    fp1 = fopen(MARKSFNAME,"r");
    if ( fp == NULL){
        printf("\nFile Not Found... ");
        return 0;
    }
    printf("\n%11s%20s%20s%10s%12s%15s%20s%12s","Stud_ID","Student Name","Father Name","Branch","Sem","City","Email","Phone\n");
    printf("-------------------------------------------------------------------------------------------------------------------\n");
    while(fread(&S,sizeof(S),1,fp)){
        printf("%11s",S.S_ID);
        printf("%20s",S.S_NAME);
        printf("%20s",S.S_FNAME);
        printf("%10s",S.S_DEPT);
        printf("%12s",S.S_SEM);
        printf("%15s",S.S_CITY);
        printf("%20s",S.S_EMAIL);
        printf("%12s\n",S.S_PNO);
    }
    fclose(fp1);
    fclose(fp);
}


void showMarksDetails()
{
    char c;
    system("cls");
    printf("Show Students Marks Record Module\n\n");
    fp1 = fopen(MARKSFNAME,"r");
    if ( fp1 == NULL){
        printf("\nFile Not Found... ");
        return 0;
    }
    while(fread(&M,sizeof(M),1,fp1)){
        printf("%11s",M.S_ID);
        printf("%5d",M.s1);
        printf("%5d",M.s2);
        printf("%5d",M.s3);
        printf("%5d",M.s4);
        printf("%5d",M.s5);
        printf("%5d\n",M.s6);
    }
    fclose(fp1);
}


void searchStudentDetail()
{
    char sid[10],c;
    double tot, per;
    system("cls");
    printf("Search Students Record Module\n\n");
    int cnt = 0;
    printf("Enter Student Roll No -- ");
    scanf("%[^\n]s",&sid);
    strupr(sid);
    fflush(stdin);
    fp = fopen(FILENAME,"r");
    fp1 = fopen(MARKSFNAME,"r");
    if(fp == NULL){
        printf("Student Information File Not Exists.. Try Later....");
        fclose(fp);
        return 0;
    }
    if(fp1 == NULL){
        printf("Marks Information File Not Exists.. Try Later....");
        fclose(fp1);
        return 0;
    }
    while(fread(&S,sizeof(S),1,fp)){
        if (strcmpi(S.S_ID,sid) == 0){
            printf("Roll No -- %s\n",S.S_ID);
            printf("Student Name -- %s\n",S.S_NAME);
            printf("Father Name -- %s\n",S.S_FNAME);
            printf("Department -- %s\n",S.S_DEPT);
            printf("Semester -- %s\n",S.S_SEM);
            printf("City -- %s\n",S.S_CITY);
            printf("Email -- %s\n",S.S_EMAIL);
            printf("Phone Number -- %s\n",S.S_PNO);
            printf("\nMarks Details -- \n");
            while(fread(&M,sizeof(M),1,fp1)){
                if (strcmpi(M.S_ID,sid) == 0){
                    printf("%s -- %d\n",sub[0],M.s1);
                    printf("%s -- %d\n",sub[1],M.s2);
                    printf("%s -- %d\n",sub[2],M.s3);
                    printf("%s -- %d\n",sub[3],M.s4);
                    printf("%s -- %d\n",sub[4],M.s5);
                    printf("%s -- %d\n",sub[5],M.s6);
                    tot = M.s1+M.s2+M.s3+M.s4+M.s5+M.s6;
                    printf("Total Marks --- %.2f / 600 \n",tot);
                    per = (tot * 100)/600;
                    printf("Percentage --- %.2f %%\n",per);
                    if ( per >= 60)
                        printf("Division - First Division\n");
                    else if ( per >= 48)
                        printf("Division - Second Division\n");
                    else if (per >= 36)
                        printf("Division - Third Division\n");
                    else
                        printf("Division - Fail\n");
                }
            }
            cnt=1;
        }
    }
    if ( cnt == 0){
        printf("\nNo Record Found .. \n\n");
    }
    fclose(fp1);
    fclose(fp);
}




void modifyStudentInfo()
{
    char sid[10],c;
    system("cls");
    printf("Modify Students Record Module\n\n");
    int cnt = 0;
    printf("Enter Student Roll No -- ");
    scanf("%[^\n]s",&sid);
    strupr(sid);
    fflush(stdin);
    fp = fopen(FILENAME,"r");
    if(fp == NULL){
        printf("Student Information File Not Exists.. Try Later....");
        fclose(fp);
        return 0;
    }
    while(fread(&S,sizeof(S),1,fp)){
        if (strcmpi(S.S_ID,sid) == 0){
            printf("Roll No -- %s\n",S.S_ID);
            printf("Student Name -- %s\n",S.S_NAME);
            printf("Father Name -- %s\n",S.S_FNAME);
            printf("Department -- %s\n",S.S_DEPT);
            printf("Semester -- %s\n",S.S_SEM);
            printf("City -- %s\n",S.S_CITY);
            printf("Email -- %s\n",S.S_EMAIL);
            printf("Phone Number -- %s\n",S.S_PNO);
            cnt=1;
        }
    }
    if ( cnt == 0){
        printf("\nNo Record Found .. \n\n");
    }
    fclose(fp1);
    fclose(fp);
}
