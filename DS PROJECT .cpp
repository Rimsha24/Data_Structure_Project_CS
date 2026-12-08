#include<iostream>
#include<string>
#include<iomanip>
#include<sstream>
using namespace std;
class Student{
	public:
	int rollNo;
	string name;
	string dept;
	int sem;
	string allocatedHall;
	int allocatedRow;
	int allocatedColumn;
	bool isAllocated;
	Student*prev;
	Student*next;
	Student(int r , string n , string d , int s)
	{
		rollNo=r;
		name=n;
		dept=d;
		sem=s;
		allocatedHall="";
		allocatedRow=0;
		allocatedColumn=0;
		isAllocated=false;
		prev=NULL;
		next=NULL;
	}
};
class StudentList{
public:
	Student*head;
	Student*tail;
	StudentList()
	{
		head=tail=NULL;
	}
	void addStudent(int r , string sn , string dep , int sem)
	{ 
	    Student*temp=head;
	    while(temp!=NULL)
		{  
			if(temp->rollNo==r)
			{
				cout<<"ID "<<r<<" already existing !"<<endl;
				cout<<"Re-enter ID : ";
				cin>>r;
				temp=head;
			}
			else{
			temp=temp->next;
		    }
		}
		Student*ns=new Student(r,sn , dep , sem);
		if(head==NULL)
		{
			head=ns;
			tail=ns;
		}
		else
		{
			tail->next=ns;
			ns->prev=tail;
			tail=ns;
		}
		cout<<"\nStudent added successfully!\n";
		
	}
void displayForward()
{
    if(head==NULL)
    {
        cout<<"No Students registered!\n";
        return;
    }

    Student*temp=head;

    cout<<"\n--------------------------- STUDENT RECORDS ---------------------------\n";

    cout<<left
        <<setw(12)<<"ID"
        <<setw(22)<<"NAME"
        <<setw(30)<<"DEPARTMENT"
        <<setw(10)<<"SEMESTER"<<endl;

    cout<<"-----------------------------------------------------------------------\n";

    while(temp!=NULL)
    {
        cout<<left
            <<setw(12)<<temp->rollNo
            <<setw(22)<<temp->name
            <<setw(30)<<temp->dept
            <<setw(10)<<temp->sem<<endl;

        temp=temp->next;
    }
}
	bool searchStudent(int id)
	{
		Student*temp=head;
		bool status=false;
		while(temp!=NULL)
		{
			if(temp->rollNo==id)
			{
			    status=true;
			    return status;
			}
			else
			temp=temp->next;
		}
		
		return status;
	}
	void updateStudentInfo(int id)
	{
	   Student*temp=head;
	   if(!searchStudent(id)){
	   	cout<<"No such id exists!\n";
	   	return;
	   }
	   int c,newId,newSem;
	   string n , nd;
	   cout<<"Which information do you wanna update?\n1-ID\n2-Name\n3-Department\n4-Semester\n";
	   cin>>c;
	   if(c==1)
	   {
	     cout<<"Enter new id : ";
	     cin>>newId;
	     
	     while(temp!=NULL){
	     	if(temp->rollNo==newId && temp->rollNo!=id)
	     	{
	     		cout<<newId<<" already existing for student "<<temp->name;
			    cout<<endl;
				cout<<"Re-enter new id : " ;
			    cin>>newId;
	            temp=head;
			 }
			 else
			  temp=temp->next;
		    }
	     
		 temp=head;
		 while(temp!=NULL)
		 {
			if(temp->rollNo==id)
			{
				
				temp->rollNo=newId;
				cout<<"ID updated successfully!\n";
				return;
			}
			temp=temp->next;
					
		 }
		 cout<<"No such student registered!\n";
       }
       else if(c==2)
      {
       	temp=head;
       	cout<<"Enter new name : ";
       	cin.ignore();
    	getline(cin,n);
       	while(temp!=NULL)
		 {
			if(temp->rollNo==id)
			{
			 temp->name=n;
		     cout<<"Name updated successfully!\n";
			 return;
			}
			temp=temp->next;
	      }
	    cout<<"No such student registered!\n";
	    }
	    else if(c==3)
        {
        temp=head;
        cout<<"Enter new department : ";
        cin.ignore();
        getline(cin,nd);
        while(temp!=NULL)
		 {
			if(temp->rollNo==id)
			{
			 temp->dept=nd;
		     cout<<"Department updated successfully!\n";
			 return;
			}
			temp=temp->next;
	      }
	      cout<<"No such student registered!\n";
        }
        else if(c==4)
        {
        temp=head;
        cout<<"Enter new Semester : ";
        cin>>newSem;
        while(temp!=NULL)
		 {
			if(temp->rollNo==id)
			{
			 temp->sem=newSem;
		     cout<<"Semester updated successfully!\n";
			 return;
			}
			temp=temp->next;
	      }
	      cout<<"No such student registered!\n";
        }
	    else
	    {
	    cout<<"Invalid Choice!\n";
	    
	   }
    }
    void displayBackward()
	{
		if(head==NULL)
		{
			cout<<"No Students registered!\n";
			return;
		}
		Student*temp=tail;	    
        cout<<"\n--------------------------- STUDENT RECORDS ---------------------------\n";

        cout<<left
        <<setw(12)<<"ID"
        <<setw(22)<<"NAME"
        <<setw(30)<<"DEPARTMENT"
        <<setw(10)<<"SEMESTER"<<endl;

        cout<<"-----------------------------------------------------------------------\n";

        while(temp!=NULL)
        {
            cout<<left
            <<setw(12)<<temp->rollNo
            <<setw(22)<<temp->name
            <<setw(30)<<temp->dept
            <<setw(10)<<temp->sem<<endl;

           temp=temp->prev;
        }
}

	void deleteStudent(int nId)
	{
		if(head==NULL)
		{
			cout<<"No students registered!\n";
			return;
		}
		Student*temp=head;
		while(temp!=NULL)
		{
			if(temp->rollNo==nId)
			{
				if(head==temp)
				{
					if(tail==temp)
					{
						head=tail=NULL;
						delete temp;
					}
					else{
					 head=head->next;
					 head->prev=NULL;
					 delete temp;
				    }
				}
				else if(tail==temp)
				{
					tail=tail->prev;
					tail->next=NULL;
					delete temp;
				}
				else{
					temp->prev->next=temp->next;
					temp->next->prev=temp->prev;
					delete temp;
				}
				cout<<"Student record deleted successfully!\n";
				return;
			}
			temp=temp->next;
		}
		cout<<"No such student registered!\n";
	}
};
class Exam{
	public:
		int examID;
		string subject;
		string date;
		string time;
		Exam(int id, string sub , string d , string t)
		{
			examID=id;
			subject=sub;
			date=d;
			time=t;
		}
};
class Hall{
	public:
		int hallID;
		string hallName;
		int capacity;
		int totalRows;
		int seatsPerRow;
		Hall*next;
		Hall(int id , string name , int cap  , int rows , int seats)
		{
			hallID=id;
			hallName=name;
			capacity=cap;
			totalRows=rows;
			seatsPerRow=seats;
			next=NULL;
		}
};
class HallManagement {
	public:	
	   Hall*head;
	   Hall*tail;
	   HallManagement()
	   {
	   	head=tail=NULL;
	   }
	   void addHall(int id , string name , int cap  , int rows , int seats)
	   {
	   	Hall*temp=head;
	   	while(temp!=NULL)
	   	{
	   		if(temp->hallID==id)
	   		{
	   			cout<<"Hall ID already existing!\n";
	   			cout<<"Re-enter hall id : ";
	   			cin>>id;
	   			temp=head;
			}
			   else
			   temp=temp->next;
		}
		if(cap<=0||rows<=0||seats<=0||cap>rows*seats)
		{
			cout<<"Invalid hall details !\n";
			return;
		}
		Hall*newHall=new Hall(id , name , cap , rows , seats);
		if(head==NULL)
		{
			head=tail=newHall;
		}
		else
		{
			tail->next=newHall;
			tail=newHall;
		}
		cout<<"Hall added successfully!\n";
		}
		void displayHalls()
		{
			if(head==NULL)
			{
				cout<<"No halls registered!\n";
				return;
			}
			Hall*temp=head;
			cout<<"---------------------------Halls Details----------------------------------\n";
			cout<<left
			    <<setw(10)<<"Hall ID"
			    <<setw(23)<<"Hall Name"
			    <<setw(12)<<"Capacity"
			    <<setw(15)<<"Rows"
			    <<setw(15)<<"Seats per Row"<<endl;
			    cout<<"\n-----------------------------------------------------------------\n";
			    while(temp!=NULL)
			    {
			     cout<<left
			         <<setw(10)<<temp->hallID
			         <<setw(23)<<temp->hallName
			         <<setw(12)<<temp->capacity
			         <<setw(15)<<temp->totalRows
			         <<setw(15)<<temp->seatsPerRow<<endl;
			         temp=temp->next;
				}
			
		}
		bool searchHall(int id)
		{
			Hall*temp=head;
			while(temp!=NULL)
			{
				if(temp->hallID==id)
				{
					return true;
				}
				temp=temp->next;
			}
			return false;
		}
void deleteHall(int id)
	{
		if(head==NULL)
		{
			cout<<"No such hall existing!\n";
			return;
		}
		Hall*temp=head;
		
	 if(head->hallID==id){
		if(head->next==NULL)
		{
		 delete head;
		 head=tail=NULL;
		 cout<<"Hall record deleted successfully!\n";
		 return;			
	     }
	else
		{
		  Hall*del=head;
		  head=head->next;
		  delete del;
		  cout<<"Hall record deleted successfully!\n";
		  return;
	    }
	}
	else
	{			
		while(temp->next!=NULL)
		{
		if(temp->next->hallID==id)
			{
			  if(temp->next==tail)
				{
					Hall*del=temp->next;
					tail=temp;
					tail->next=NULL;
					delete del;
				}
				else{
					 Hall*del=temp->next;
					 temp->next=del->next;
					 delete del;
				}
				cout<<"Hall record deleted successfully!\n";
				return;
			}
			temp=temp->next;
		}
		cout<<"No such hall existing!\n";
    }
	}
	void updateHall(int id)
	{
	   Hall*temp=head;
	   if(!searchHall(id)){
	   	cout<<"No such hall exists!\n";
	   	return;
	   }
	   int ch , newCap,newHId, newRows , newNS ;
	   string newName ;
	   cout<<"Which information do you wanna update?\n1-ID\n2-Name\n3-Capacity\n4-No of rows\n5-No of seats per row\n";
	   cin>>ch;
	   if(ch==1)
	   {
	     cout<<"Enter new id : ";
	     cin>>newHId;
	     
	     while(temp!=NULL){
	     	if(temp->hallID==newHId && temp->hallID!=id)
	     	{
	     		cout<<newHId<<" already existing for hall "<<temp->hallName;
			    cout<<endl;
				cout<<"Re-enter new id : " ;
			    cin>>newHId;
	            temp=head;
			 }
			 else
			  temp=temp->next;
		    }
	     
		 temp=head;
		 while(temp!=NULL)
		 {
			if(temp->hallID==id)
			{
				
				temp->hallID=newHId;
				cout<<"ID updated successfully!\n";
				return;
			}
			temp=temp->next;
					
		 }
		 cout<<"No such hall registered!\n";
       }
       else if(ch==2)
      {
       	temp=head;
       	cout<<"Enter new name : ";
       	cin.ignore();
    	getline(cin,newName);
       	while(temp!=NULL)
		 {
			if(temp->hallID==id)
			{
			 temp->hallName=newName;
		     cout<<"Name updated successfully!\n";
			 return;
			}
			temp=temp->next;
	      }
	    cout<<"No such hall registered!\n";
	    }
	    else if(ch==3)
    {
        temp=head;
        cout<<"Enter new capacity : ";
        cin>>newCap;
        	
        while(temp!=NULL)
		 {
			if(temp->hallID==id)
			{
				if(newCap > 0 && newCap <= temp->totalRows * temp->seatsPerRow)
	        {        	
			 temp->capacity=newCap;
		     cout<<"Capacity updated successfully!\n";
			 
			}
			else{
				cout<<"Invalid Capacity!\n ";
			}
			return;
	     }
			temp=temp->next;
	      }
	      cout<<"No such hall registered!\n";
        }
     
        else if(ch==4)
     {
        temp=head;
        cout<<"Enter new number of total rows : ";
        cin>>newRows;
        
        while(temp!=NULL)
		 {
			if(temp->hallID==id)
			{
			if(newRows > 0 && temp->capacity <= newRows * temp->seatsPerRow)
            {
			 temp->totalRows=newRows;
		     cout<<"No. of rows updated successfully!\n";
			 return;
			}
			else
			{
				cout<<"Invalid no of rows!\n";
			}
			return;
		    }
			temp=temp->next;
	      }
	      cout<<"No such hall registered!\n";
        }
     
        else if(ch==5)
        {
          temp=head;
          cout<<"Enter new no of total seats : ";
          cin>>newNS;
          
          while(temp!=NULL)
		 {
			if(temp->hallID==id)
			{
			 if(newNS > 0 && temp->capacity <= temp->totalRows * newNS)
            {
			 temp->seatsPerRow=newNS;
		     cout<<"No. of seats per row updated successfully!\n";
			}
			else
			{
				cout<<"Invalid no of seats per row!\n";
			}
			return;
	        }
			temp=temp->next;
	      }
	      cout<<"No such hall registered!\n";
        }
    
	    else
	    {
	    cout<<"Invalid Choice!\n";
	    
	   }
    }
		
};
class ExamManagement
{
public:
    Exam* exams[100];
    int count;

    ExamManagement()
    {
        count = 0;

        for(int i = 0; i < 100; i++)
        {
            exams[i] = NULL;
        }
    }

    void addExam(int id, string sub, string d, string t)
    {
        if(count == 100)
        {
            cout << "Exam limit reached!\n";
            return;
        }

        
        for(int i = 0; i < count; i++)
        {
            if(exams[i]->examID == id)
            {
                cout << "Exam ID already existing!\n";
                cout << "Re-enter Exam ID: ";
                cin >> id;

                i = -1;
            }
        }

        exams[count] = new Exam(id, sub, d, t);
        count++;

        cout << "Exam added successfully!\n";
    }

    bool searchExam(int id)
    {
        for(int i = 0; i < count; i++)
        {
            if(exams[i]->examID == id)
            {
                return true;
            }
        }

        return false;
    }

    void displayExams()
    {
        if(count == 0)
        {
            cout << "No exams registered!\n";
            return;
        }

        cout << "\n----------------------- EXAM RECORDS -----------------------\n";

        cout << left
             << setw(12) << "EXAM ID"
             << setw(22) << "SUBJECT"
             << setw(18) << "DATE"
             << setw(15) << "TIME" << endl;

        cout << "-------------------------------------------------------------\n";

        for(int i = 0; i < count; i++)
        {
            cout << left
                 << setw(12) << exams[i]->examID
                 << setw(22) << exams[i]->subject
                 << setw(18) << exams[i]->date
                 << setw(15) << exams[i]->time << endl;
        }
    }

    void updateExam(int id)
    {
        if(!searchExam(id))
        {
            cout << "No such exam exists!\n";
            return;
        }

        int choice;
        string newSubject, newDate, newTime;
        int newID;

        cout << "\n1. Update Exam ID\n";
        cout << "2. Update Subject\n";
        cout << "3. Update Date\n";
        cout << "4. Update Time\n";
        cout << "Enter choice: ";
        cin >> choice;

        int index = -1;

        for(int i = 0; i < count; i++)
        {
            if(exams[i]->examID == id)
            {
                index = i;
                break;
            }
        }

        if(choice == 1)
        {
            cout << "Enter new Exam ID: ";
            cin >> newID;

            for(int i = 0; i < count; i++)
            {
                if(exams[i]->examID == newID && i != index)
                {
                    cout << "Exam ID already existing!\n";
                    cout << "Re-enter Exam ID: ";
                    cin >> newID;
                    i = -1;
                }
            }

            exams[index]->examID = newID;
            cout << "Exam ID updated successfully!\n";
        }
        else if(choice == 2)
        {
            cout << "Enter new Subject: ";
            cin.ignore();
            getline(cin, newSubject);

            exams[index]->subject = newSubject;
            cout << "Subject updated successfully!\n";
        }
        else if(choice == 3)
        {
            cout << "Enter new Date: ";
            cin >> newDate;

            exams[index]->date = newDate;
            cout << "Date updated successfully!\n";
        }
        else if(choice == 4)
        {
            cout << "Enter new Time: ";
            cin >> newTime;

            exams[index]->time = newTime;
            cout << "Time updated successfully!\n";
        }
        else
        {
            cout << "Invalid Choice!\n";
        }
    }

    void deleteExam(int id)
    {
        int index = -1;

        for(int i = 0; i < count; i++)
        {
            if(exams[i]->examID == id)
            {
                index = i;
                break;
            }
        }

        if(index == -1)
        {
            cout << "No such exam exists!\n";
            return;
        }

        delete exams[index];

        for(int i = index; i < count - 1; i++)
        {
            exams[i] = exams[i + 1];
        }

        exams[count - 1] = NULL;
        count--;

        cout << "Exam deleted successfully!\n";
    }

    
};
void allocateSeats(StudentList& sl, HallManagement& hm)
{
    if(sl.head == NULL)
    {
        cout << "No students registered!\n";
        return;
    }

    if(hm.head == NULL)
    {
        cout << "No halls registered!\n";
        return;
    }

    Student* student = sl.head;
    while(student != NULL)
    {
        student->allocatedHall = "";
        student->allocatedRow = 0;
        student->allocatedColumn = 0;
        student->isAllocated = false;
        student = student->next;
    }
   
    string groupDept[100];
    int groupSem[100];
    int totalGroups = 0;

    student = sl.head;
    while(student != NULL)
    {
        bool found = false;

        for(int i = 0; i < totalGroups; i++)
        {
            if(groupDept[i] == student->dept &&
               groupSem[i] == student->sem)
            {
                found = true;
                break;
            }
        }

        if(!found && totalGroups < 100)
        {
            groupDept[totalGroups] = student->dept;
            groupSem[totalGroups] = student->sem;
            totalGroups++;
        }

        student = student->next;
    }

    if(totalGroups == 0)
    {
        cout << "No student groups found!\n";
        return;
    }

    int totalAllocated = 0;
    Hall* hall = hm.head;

    while(hall != NULL)
    {
        if(hall->totalRows > 50 || hall->seatsPerRow > 50)
        {
            cout << "\nHall " << hall->hallName
                 << " skipped: dimensions exceed 50 x 50.\n";
            hall = hall->next;
            continue;
        }

        Student* seats[50][50] = {NULL};
        int hallAllocated = 0;
        int column = 0;

        
        for(int g = 0;
            g < totalGroups &&
            column < hall->seatsPerRow &&
            hallAllocated < hall->capacity;
            g++)
        {
            bool groupHasStudents = false;

            student = sl.head;
            while(student != NULL)
            {
                if(!student->isAllocated &&
                   student->dept == groupDept[g] &&
                   student->sem == groupSem[g])
                {
                    groupHasStudents = true;
                    break;
                }
                student = student->next;
            }

            if(!groupHasStudents)
                continue;

            
            for(int row = 0;
                row < hall->totalRows &&
                hallAllocated < hall->capacity;
                row++)
            {
                student = sl.head;

                while(student != NULL)
                {
                    if(!student->isAllocated &&
                       student->dept == groupDept[g] &&
                       student->sem == groupSem[g])
                    {
                        break;
                    }
                    student = student->next;
                }

                if(student == NULL)
                    break;

                seats[row][column] = student;
                student->allocatedHall = hall->hallName;
                student->allocatedRow = row + 1;
                student->allocatedColumn = column + 1;
                student->isAllocated = true;

                hallAllocated++;
                totalAllocated++;
            }

            column++;
        }

        if(hallAllocated > 0)
        {
            cout << "\n========== HALL: "
     << hall->hallName << " ==========\n";


cout << left << setw(12) << "ROW";

for(int c = 0; c < hall->seatsPerRow; c++)
{
    cout << left << setw(6) << "Column"
         << c + 1 << setw(17) << "";
}
cout << endl;


for(int r = 0; r < hall->totalRows; r++)
{
    cout << left << setw(12) << r + 1;

    for(int c = 0; c < hall->seatsPerRow; c++)
    {
        if(seats[r][c] != NULL)
        {
         stringstream ss;

          ss << seats[r][c]->rollNo << "-"
          << seats[r][c]->dept << " S"
          << seats[r][c]->sem;

cout << left << setw(22) << ss.str();
        }
        else
        {
            cout << left << setw(24) << "[Empty]";
        }
    }

    cout << endl;
}

cout << "Students allocated in this hall: "
     << hallAllocated << endl;
        }

        hall = hall->next;
    }

    int totalStudents = 0;
    student = sl.head;
    while(student != NULL)
    {
        totalStudents++;
        student = student->next;
    }

    cout << "\n========== ALLOCATION SUMMARY ==========\n";
    cout << "Total students: " << totalStudents << endl;
    cout << "Total students allocated: " << totalAllocated << endl;
    cout << "Unallocated students: "
         << totalStudents - totalAllocated << endl;

    if(totalAllocated == 0)
        cout << "No seats could be allocated. Check hall details.\n";
}

void searchStudentSeat(StudentList& sl)
{
    int roll;

    cout << "\nEnter student ID: ";
    cin >> roll;

    Student* temp = sl.head;

    while(temp != NULL)
    {
        if(temp->rollNo == roll)
        {
            cout << "\nStudent Found!\n";

            cout << "ID: " << temp->rollNo << endl;
            cout << "Name: " << temp->name << endl;
            cout << "Department: " << temp->dept << endl;
            cout << "Semester: " << temp->sem << endl;

            if(temp->isAllocated)
            {
                cout << "\n----- SEATING DETAILS -----\n";

                cout << "Hall: "
                     << temp->allocatedHall << endl;

                cout << "Row: "
                     << temp->allocatedRow << endl;

                cout << "Column: "
                     << temp->allocatedColumn << endl;
            }
            else
            {
                cout << "\nNo seat allocated to this student!\n";
            }

            return;
        }

        temp = temp->next;
    }

    cout << "\nStudent not found!\n";
}

int main()
{
    StudentList sl;
    HallManagement hm;
    ExamManagement em;

    int choice;

    do
    {
        cout << "\n========== SEATWISE ==========\n";
        cout << "1. Student Management\n";
        cout << "2. Hall Management\n";
        cout << "3. Exam Management\n";
        cout << "4. Seat Allocation\n";
        cout << "5. Search Student Seat\n";
        cout << "6. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        if(choice == 1)
        {
        
	int ch,id,sem;
	string sName,dep;
    do{
    	cout<<"1.Add Student\n2.Delete Student\n3.Update Record\n4.Search Student\n5.Forward Display\n6.Backward display\n7.Back to main menu\n";
    	cout<<"Enter your choice : ";
		cin>>ch;
    	if(ch==1)
    	{
    		cout<<"Enter ID : ";
    		cin>>id;
    		cout<<"Enter Name : ";
    		cin.ignore();
    		getline(cin,sName);
    		cout<<"Enter department : ";
    		getline(cin,dep);
    		cout<<"Enter semester : ";
    		cin>>sem;
    		sl.addStudent(id,sName,dep,sem);
		}
		else if(ch==2){
			cout<<"Enter id : ";
			cin>>id;
			sl.deleteStudent(id);
		}
		else if(ch==3)
		{
			cout<<"Enter id : ";
			cin>>id;
			sl.updateStudentInfo(id);
	    }
	    else if(ch==4)
		{
	    	cout<<"Enter id : ";
     		cin>>id;
			if(sl.searchStudent(id)){
			cout<<"Student found!\n";
		
		   }
		   else
		   cout<<"No such student registered!\n";
	}
		else if(ch==5)
		{
		   sl.displayForward(); 	
		}
		else if(ch==6)
		{
			sl.displayBackward();
		}
		else if(ch==7)
		{   
		    cout << "Returning to Main Menu...\n";
		
		}
		else
		{
			cout<<"Invalid Choice!\n";
			
		}
		
	}while(ch!=7);

        }
        else if(choice == 2)
        {
        
	     int hallChoice, hallID, cap, rows, seats;
         string hallName;

do
{
    cout<<"\n--------------------- HALL MANAGEMENT --------------------\n";
    cout<<"1. Add Hall\n";
    cout<<"2. Delete Hall\n";
    cout<<"3. Update Hall\n";
    cout<<"4. Search Hall\n";
    cout<<"5. Display All Halls\n";
    cout<<"6. Back to Main Menu\n";

    cout<<"Enter your choice: ";
    cin>>hallChoice;

    if(hallChoice==1)
    {
        cout<<"Enter Hall ID: ";
        cin>>hallID;

        cout<<"Enter Hall Name: ";
        cin.ignore();
        getline(cin,hallName);

        cout<<"Enter Capacity: ";
        cin>>cap;

        cout<<"Enter Total Rows: ";
        cin>>rows;

        cout<<"Enter Seats Per Row: ";
        cin>>seats;

        hm.addHall(hallID,hallName,cap,rows,seats);
    }
    else if(hallChoice==2)
    {
        cout<<"Enter Hall ID to delete: ";
        cin>>hallID;

        hm.deleteHall(hallID);
    }
    else if(hallChoice==3)
    {
        cout<<"Enter Hall ID to update: ";
        cin>>hallID;

        hm.updateHall(hallID);
    }
    else if(hallChoice==4)
    {
        cout<<"Enter Hall ID to search: ";
        cin>>hallID;

        if(hm.searchHall(hallID))
            cout<<"Hall found!\n";
        else
            cout<<"No such hall exists!\n";
    }
    else if(hallChoice==5)
    {
        hm.displayHalls();
    }
    else if(hallChoice==6)
    {
        cout<<"Returning to Main Menu...\n";
    }
    else
    {
        cout<<"Invalid Choice!\n";
    }

}while(hallChoice!=6);
        }
        else if(choice == 3)
        {
            int examChoice, examID;
            string subject, date, time;

do
{
    cout << "\n========== EXAM MANAGEMENT ==========\n";
    cout << "1. Add Exam\n";
    cout << "2. Delete Exam\n";
    cout << "3. Update Exam\n";
    cout << "4. Search Exam\n";
    cout << "5. Display All Exams\n";
    cout << "6. Back to Main Menu\n";
    cout << "Enter your choice: ";
    cin >> examChoice;

    if(examChoice == 1)
    {
        cout << "Enter Exam ID: ";
        cin >> examID;

        cout << "Enter Subject: ";
        cin.ignore();
        getline(cin, subject);

        cout << "Enter Date (DD-MM-YYYY): ";
        cin >> date;

        cout << "Enter Time: ";
        cin >> time;

        em.addExam(examID, subject, date, time);
    }
    else if(examChoice == 2)
    {
        cout << "Enter Exam ID: ";
        cin >> examID;

        em.deleteExam(examID);
    }
    else if(examChoice == 3)
    {
        cout << "Enter Exam ID: ";
        cin >> examID;

        em.updateExam(examID);
    }
    else if(examChoice == 4)
    {
        cout << "Enter Exam ID: ";
        cin >> examID;

        if(em.searchExam(examID))
            cout << "Exam found!\n";
        else
            cout << "No such exam exists!\n";
    }
    else if(examChoice == 5)
    {
        em.displayExams();
    }
    else if(examChoice == 6)
    {
        cout << "Returning to Main Menu...\n";
    }
    else
    {
        cout << "Invalid Choice!\n";
    }

} while(examChoice != 6);

        }
        else if(choice == 4)
        {
           allocateSeats(sl,hm);
           
        }
        else if(choice == 5)
        {
            searchStudentSeat(sl);
        }
        else if(choice==6)
        {
            cout << "EXITING SEATWISE.......\n";
        }
        else
        {
        	cout<<"Invalid choice! Try again.\n";
		}

    }while(choice != 6);

    return 0;
}

    

