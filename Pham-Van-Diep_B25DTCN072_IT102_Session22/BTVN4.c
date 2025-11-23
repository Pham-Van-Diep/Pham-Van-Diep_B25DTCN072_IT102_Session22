#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef struct{
	char day[3];
	char month[3];
	char year[5];
}Managerdate;

typedef struct{
	char id[50];
	char name[50];
	Managerdate managerdates;
	float sumMoney;
	char status[50];
}Manager;

void enterManager(Manager *managers,int *length){
	int size;
	printf("Nhap vao so don hang muon them: ");
	scanf("%d",&size);
	getchar();
	
	for(int i=0; i<size; i++){
		Manager manager;
		
		printf("Nhap vao ma don hang: ");
		fgets(manager.id,sizeof(manager.id),stdin);
		manager.id[strcspn(manager.id,"\n")]=0;
		
		printf("Nhap vao ten khach hang: ");
		fgets(manager.name,sizeof(manager.name),stdin);
		manager.name[strcspn(manager.name,"\n")]=0;
		
		printf("Nhap vao ngay/thang/nam dat hang: ");
		scanf("%2s/%2s/%4s",manager.managerdates.day,manager.managerdates.month,manager.managerdates.year);
		getchar();
		
		printf("Nhap vao tong tien cua don hang: ");
		scanf("%f",&manager.sumMoney);
		getchar();
		
		printf("Nhap vao trang thai cua don hang(DANG XU LY | DANG GIAO | HUY): ");
		fgets(manager.status,sizeof(manager.status),stdin);
		manager.status[strcspn(manager.status,"\n")]=0;
		
		managers[*length+i]=manager;
	}
	*length+=size;
	printf("NHAP THANH CONG !");
}

void displayManager(Manager *managers, int length){
	if(length<=0){
		printf("DANH SACH TRONG !");
		return;
	}
	printf("_________DANH SACH KHACH HANG________\n");
	for(int i=0; i<length; i++){
		printf("ID: %s\nNAME: %s\nORDERDATE: %s/%s/%s\nSUMMONEY: %.3f\nSTATUS: %s\n",
		managers[i].id,
		managers[i].name,
		managers[i].managerdates.day,
		managers[i].managerdates.month,
		managers[i].managerdates.year,
		managers[i].sumMoney,
		managers[i].status);
	}
	printf("\n");
}

void updateManager(Manager *managers, int length){
	char id[50];
	getchar();
	printf("Nhap vao ID can cap nhap: ");
	fgets(id,sizeof(id),stdin);
	id[strcspn(id,"\n")]=0;
	
	int pos = -1;
	for(int i = 0; i < length; i++){
		if(strcmp(managers[i].id, id) == 0){
			printf("Nhap vao trang thai moi(DANG XU LY | DANG GIAO | HUY): ");
			fgets(managers[i].status,sizeof(managers[i].status),stdin);
			managers[i].status[strcspn(managers[i].status,"\n")]=0;
			printf("Cap nhap thanh cong!");
			return;
		}
	}
	printf("Khong tim thay %s trong danh sach\n",id);
}

void deleteManager(Manager *managers, int *length){
	char id[50];
	getchar();
	printf("Nhap vao id muon xoa: ");
	fgets(id,sizeof(id),stdin);
	id[strcspn(id,"\n")]=0;
	
	for(int i=0; i<*length; i++){
		if(strcmp(managers[i].id,id)==0){
			for(int j=i; j<*length-1; j++){
			managers[j]=managers[j+1];
			}
			(*length)--;
			printf("XOA THANH CONG!\n");
			return;
		}
	}
	printf("Khong tim thay %s trong danh sach\n",id);
}

void arrangeManager(Manager *managers, int length){
    if(length <= 0){
        printf("DANH SACH TRONG!\n");
        return;
    }
    for(int i = 0; i < length - 1; i++){
        for(int j = i + 1; j < length; j++){
            if(managers[i].sumMoney > managers[j].sumMoney){
                Manager temp = managers[i];
                managers[i] = managers[j];
                managers[j] = temp;
            }
        }
    }
    printf("MANG DA DUOC SAP XEP THEO TONG TIEN!\n");
}

void searchManager(Manager *managers, int length){
	char id[50];
	getchar();
	printf("Nhap vao ID muon tim: ");
	fgets(id,sizeof(id),stdin);
	id[strcspn(id,"\n")]=0;
	
	int pos=-1;
	printf("___KET QUA TIM KIEM_____\n");
	for(int i=0; i<length; i++){
		if(strcmp(managers[i].id, id)==0){
			printf("ID: %s\nNAME: %s\nORDERDATE: %s/%s/%s\nSUMMONEY: %.3f\nSTATUS: %s\n",
				managers[i].id,
				managers[i].name,
				managers[i].managerdates.day,
				managers[i].managerdates.month,
				managers[i].managerdates.year,
				managers[i].sumMoney,
				managers[i].status);
            pos=0;
            break;
		}
	}
	if(pos==-1){
		printf("Khong tim thay sinh vien co %s nay",id);
	}
}

int main (){
	int choice=0, length=0;
	Manager managers[100];
	
	do{
	printf("\n*******MENU*********\n");
	printf("1.Nhap thong tin don hang\n");
	printf("2.Hien thi thong tin don hang\n");
	printf("3.Cap nhap trang thai don hang\n");
	printf("4.Xoa don hang theo ma don\n");
	printf("5.Sap xep don hang theo tong tien\n");
	printf("6.Tim kiem don hang theo ma don\n");
	printf("7.Thoat\n");
	printf("Vui long chon cac chuc nang 1->7: ");
	scanf("%d",&choice);
	
	switch(choice){
		case 1:{
			enterManager(managers,&length);
			break;
		}
		case 2:{
			displayManager(managers,length);
			break;
		}
		case 3:{
			updateManager(managers,length);
			break;
		}
		case 4:{
			deleteManager(managers,&length);
			break;
		}
		case 5:{
			arrangeManager(managers,length);
			break;
		}
		case 6:{
			searchManager(managers,length);
			break;
		}
		case 7:{
			printf("TAM BIET!!!!!");
			break;
		}
		default:{
			printf("VUI LONG CHON LAI TU 1->7!!");
			break;
		}
	}
	}while(choice!=7);
}