//(Mod Deore B4-137)
#include<iostream>
using namespace std;
class bloodbank{
	public:
		//declaration of member variable
		char name[20];
		int donar_id;
		char blood_group;
		
	public:
		void read(){
			cout<<"Enter name: ";
			cin>>name;
			cout<<"Enter id: ";
			cin>>donar_id;
			cout<<"Enter blood group: ";
			cin>>blood_group;
		}
		void display(){
			cout<<"Donar Name: "<<name<<endl;
			cout<<"Donar Id: "<<donar_id<<endl;
			cout<<"Donar Blood Group: "<<blood_group<<endl;
		}
		int search(char bl){
			if(blood_group==bl){
				return 1;
			}
			else{
				return 0;
			}
		}
		int search1(int k){
			if(donar_id==k){
				return 1;
			}
			else{
				return 0;
			}
		}
		
		void update(){
			int a;
			cout<<"do you want to update the name(0/1): ";
			cin>>a;
			if(a==1){
				cout<<"Enter the new name: ";
				cin>>name;
			}
			cout<<"Do you want to udpate the blood group";
			cin>>a;
			if(a==1){
				cout<<"Entre the new blood group : ";
				
				cin>>blood_group;
			}
			
			
		}
};
int main(){
	int n;
	cout<<"enter the number you have to made a data entry: ";
	cin>>n;
	int ch;
	int ans;
	int key;
	int flag=0;
	bloodbank d[n];
//	for (int i=0;i<2;i++){
//		d[i].read();
//		d[i].display();
//	}
	do{
		cout<<"1.Read\n"<<"2.Display\n"<<"3.Search\n"<<"4.Update\n"<<"5.Insert\n"<<"6.Delete\n"<<"7.Sorting\n";
		cout<<"Enter the operation number: ";
		cin>>ch;
		char bl;
		switch(ch){
			case 1:
				for(int i=0;i<n;i++){
					d[i].read();
					}
					break;
			case 2:
				for(int i=0;i<n;i++){
					d[i].display();
				}
				break;
			case 3:
//				int flag=0;
				cout<<"Enter the blood group to search : "	;
				cin>>bl;
				for(int i=0;i<n;i++){
					if(d[i].search(bl)==1){
						cout<<"Data found.";
						d[i].display();
						flag=1;
					}
				}
			    	if(flag==1){
			    		cout<<"Data Found\n";
					}
					else{
						cout<<"Data not found here!\n";
					}
				
				break;
			case 4:
//					int flag=0;
					int k;
					cout<<"Enter the donar id: ";
					cin>>k;
					for(int i=0;i<n;i++)
					{
						if(d[i].search1(k)==1){
							d[i].update();
							flag=1;
						}
						}
				break;
			case 5:
    				cout << "Enter the donar id you have to insert the data : " ;
    				cin >> key;
    				if (1) {
       					 for (int i=0; i<n;i++) {
            				if (d[i].search1(key)==1) {
               						 flag=1;
                		cout<<"Record Found\n";

                	// Shift elements to make space
                			for (int j=n;j>i+1;j--) {
                   			 d[j]=d[j-1];
                		}

               			 // Insert new record at i+1
                					d[i+1].read();
                			n++;
                				cout<<"Successfully!!!!!\n";
                			break; // Stop after insertion
            			}
        				}
        					if (flag==0)
         				   cout << "Record not found!\n";
    				}
    			break;

		case 6:
    			cout<<"Enter the index to delete: ";
    			cin>>key;
    				for(int i=0; i<n;i++) {
        			if (d[i].search1(key) == 1) {
            	flag = 1;
            		cout << "Record found!\n";
            		for (int j=i;j<n-1;j++) {
                	d[j] = d[j+1];
            		}
            			n--;
            		break; // Stop after deletion
       					 }
    				}
    				if (flag==0)
      				  cout << "Record Not found\n";
    				break;
		

			case 7:
				
				for(int i=0;i<n;i++){
					for(int j=n;j>i;j--){
						if(d[i].donar_id>d[j].donar_id){
							bloodbank temp=d[i];
							d[i]=d[j];
							d[j]=temp;
							
						}
					}
				}
				for(int i=0;i<n;i++){
					d[i].display();
					cout<<endl;
				}
				break;
				
			default:cout<<"Enter the Valid Choice!\n";
			}
		cout<<"Do you want to continue 1/0";
		cin>>ans;
	
	}while(ans==1);
	return 0;
}

