#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define Book_MAX 100
#define FILE_name "Book.txt"

typedef struct {
    int id;
    char name[30];
    char author[50];
    float price;
    int num;//库存
} Book;

Book BookList[Book_MAX];
int BookCount=0;

// 函数声明
void menu();
void loadData();    // 从文件加载数据
void saveData();    // 保存数据到文件
void addBook();     // 添加图书
void showAll();     // 显示所有图书
void searchBook();  // 查询图书
void modifyBook();  // 修改图书
void deleteBook();  // 删除图书
void borrowBook();  // 借阅图书
void returnBook();  // 归还图书

// 辅助函数：清除fgets读取遗留的换行
void trimNewline(char *str)
{
    size_t len = strlen(str);
    if(len > 0 && str[len-1] == '\n')
        str[len-1] = '\0';
}

int main(){
    int choice;
    loadData();
    while(1){
        menu();
        printf("请输入你的选择：");
        scanf("%d",&choice);
        getchar();
        switch(choice){
            case 1:
                addBook();
                break;
            case 2:
                showAll();
                break;
            case 3:
                searchBook();
                break;
            case 4:
                modifyBook();
                break;
            case 5:
                deleteBook();
                break;
            case 6:
                borrowBook();
                break;
            case 7:
                returnBook();
                break;
            case 0:
                saveData();
                printf("数据已保存，程序退出！\n");
                system("pause");
                return 0;
            default:
                printf("输入错误，请重新输入！\n");
                system("pause");
                break;
        }
        system("cls");
    }
    return 0;
}

void menu() {
    printf("====================图书管理系统====================\n");
    printf("1. 添加图书\n");
    printf("2. 显示全部图书\n");
    printf("3. 查询图书\n");
    printf("4. 修改图书信息\n");
    printf("5. 删除图书\n");
    printf("6. 借阅图书\n");
    printf("7. 归还图书\n");
    printf("0. 退出系统并保存数据\n");
    printf("====================================================\n");
}

void loadData(){
    FILE *fp=fopen(FILE_name,"r");
    if(fp==NULL){
        return;
    }
    while(fscanf(fp,"%d %s %s %f %d",
        &BookList[BookCount].id,
        BookList[BookCount].name,
        BookList[BookCount].author,
        &BookList[BookCount].price,
        &BookList[BookCount].num)!=EOF){
            BookCount++;
    }
    fclose(fp);
}

// ==========修复saveData============
void saveData(){
    FILE *fp=fopen(FILE_name,"w");
    if(fp==NULL){
        printf("文件打开失败，数据保存失败！\n");
        return;
    }
    for(int i=0;i<BookCount;i++){
        fprintf(fp,"%d %s %s %.2f %d\n",
            BookList[i].id,
            BookList[i].name,
            BookList[i].author,
            BookList[i].price,
            BookList[i].num);
    }
    fclose(fp);
}

// ==========修复addBook循环嵌套错误，gets替换fgets=========
void addBook(){
    if(BookCount>=Book_MAX){
        printf("图书数量已达上限，无法添加新图书！\n");
        system("pause");
        return;
    }
    Book b;
    printf("请输入图书编号：");
    scanf("%d",&b.id);
    getchar();

    //查重（单独循环，不嵌套录入代码）
    for(int i=0;i<BookCount;i++){
        if(BookList[i].id==b.id){
            printf("图书编号已存在，请重新输入！\n");
            system("pause");
            return;
        }
    }

    printf("请输入图书名称：");
    fgets(b.name, sizeof(b.name), stdin);
    trimNewline(b.name);

    printf("请输入图书作者名称：");
    fgets(b.author, sizeof(b.author), stdin);
    trimNewline(b.author);

    printf("请输入图书价格：");
    scanf("%f",&b.price);
    getchar();
    printf("请输入图书库存数量：");
    scanf("%d",&b.num);

    BookList[BookCount++] = b;
    printf("添加成功！\n");
    system("pause");
}

void showAll(){
    if(BookCount==0){
        printf("暂无图书信息，请先添加图书！\n");
        system("pause");
        return;
    }
    printf("图书编号\t图书名称\t图书作者\t图书价格\t库存数量\n");
    printf("------------------------------------------------------------\n");
    for(int i=0;i<BookCount;i++){
        printf("%d\t\t%s\t\t%s\t\t%.2f\t\t%d\n",
            BookList[i].id,
            BookList[i].name,
            BookList[i].author,
            BookList[i].price,
            BookList[i].num);
    }
    system("pause");
}

// =========修复searchBook大括号位置错误========
void searchBook(){
    int id,flag=0;
    printf("请输入要查找的图书编号：");
    scanf("%d",&id);
    for(int i=0;i<BookCount;i++){
        if(BookList[i].id==id){
            printf("找到图书：\n");
            printf("图书编号:%d\t图书名称:%s\t图书作者:%s\t图书价格:%.2f\t库存数量:%d\n",
                BookList[i].id,
                BookList[i].name,
                BookList[i].author,
                BookList[i].price,
                BookList[i].num
            );
            flag=1;
            break;
        }
    }
    if(!flag){
        printf("未找到该图书，请检查编号是否正确！\n");
    }
    system("pause");
}

// =========修复modifyBook缺少库存录入、逻辑问题========
void modifyBook(){
    int id,i,flag=0;
    printf("请输入要修改的图书编号：");
    scanf("%d",&id);
    getchar();
    for(i=0;i<BookCount;i++){
        if(BookList[i].id==id){
            printf("请输入新书名：");
            fgets(BookList[i].name, sizeof(BookList[i].name), stdin);
            trimNewline(BookList[i].name);

            printf("请输入新作者名：");
            fgets(BookList[i].author, sizeof(BookList[i].author), stdin);
            trimNewline(BookList[i].author);

            printf("请输入新书价格：");
            scanf("%f",&BookList[i].price);
            getchar();
            printf("请输入新库存数量：");
            scanf("%d",&BookList[i].num);

            flag=1;
            printf("修改成功！\n");
            break;
        }
    }
    if(!flag)
        printf("未找到该图书，请检查编号是否正确！\n");
    system("pause");
}

// =========修复deleteBook打印位置错误========
void deleteBook(){
    int id,i,j,flag=0;
    printf("请输入要删除的图书编号：");
    scanf("%d",&id);
    getchar();
    for(i=0;i<BookCount;i++){
        if(BookList[i].id==id){
            for(j=i;j<BookCount-1;j++){
                BookList[j]=BookList[j+1];
            }
            flag=1;
            BookCount--;
            break;
        }
    }
    if(flag)
        printf("删除成功！\n");
    else
        printf("未找到该图书，请检查编号是否正确！\n");
    system("pause");
}

void borrowBook(){
    int id,i,flag=0;
    printf("请输入要借阅的图书编号：");
    scanf("%d",&id);
    getchar();
    for(i=0;i<BookCount;i++){
        if(BookList[i].id==id){
            if(BookList[i].num==0){
                printf("该图书库存不足，无法借阅！\n");
            }else{
                BookList[i].num--;
                printf("借阅成功！剩余库存：%d\n",BookList[i].num);
            }
            flag=1;
            break;
        }
    }
    if(!flag)
        printf("未找到该图书，请检查编号是否正确！\n");
    system("pause");
}

// =========修复函数名拼写错误 retrun → return =========
void returnBook(){
    int id,i,flag=0;
    printf("请输入要归还的图书编号：");
    scanf("%d",&id);
    getchar();
    for(i=0;i<BookCount;i++){
        if(BookList[i].id==id){
            BookList[i].num++;
            flag=1;
            printf("归还成功！当前库存：%d\n",BookList[i].num);
            break;
        }
    }
    if(!flag)
        printf("未找到该图书，请检查编号是否正确！\n");
    system("pause");
}