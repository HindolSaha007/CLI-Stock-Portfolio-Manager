#include<iostream>
#include<fstream>
#include<iomanip>
#include<string.h>
#include<cctype>

using namespace std;

class Stock_Manager
{

    protected:
    	//structure of stocks
        struct Portfolio
        {
            char name_of_the_stock[21];
            double price;
            double brokerage;
            char category[31];
            int qty_bought;
        };
        
        struct history
        {
        	char name[21];
        	char sector[31];
        	int qty;
        	double price;
		};
		
		struct sort
		{
			char sector[31];
		};
		
		void save_hist(const Portfolio &e)
		{
			history h;
			strcpy(h.name, e.name_of_the_stock);
			strcpy(h.sector, e.category);
			h.qty = e.qty_bought;
			h.price = e.price;
			strcpy(h.sector, e.category);
			ofstream wr("Stock_history.bin", ios::app | ios::binary);
			wr.write((char*)&h, sizeof(h));
		}
    
    public:
    	
    	//check if the input is empty or not
    	bool isempty(const string& s)
    	{
    		if (s.empty())
    		{
    			return true;
			}
			return false;
		}
		
		//check if amt entered is negative
		bool isnegative(double x)
		{
			if (x < 0)
			{
				return true;
			}
			return false;
		}
    	
    	//checking if the input is an integer
    	bool isInt(const string& str)
    	{
    		if (str.empty())
    		{
    			return false;
			}
			
			size_t start = 0;
			if(str[0] == '-' || str[0] == '+')
			{
				if (str.length() == 1)
				{
					return false;
				}
				start = 1;
			}
			
			for (size_t i = start; i < str.length(); ++i)
			{
				if (!isdigit(static_cast < unsigned char > (str[i])))
				{
					return false;
				}
			}
			return true;
		}
    	
    	//checking if stock is available
    	bool check_if_stock_is_avl(const char x[])
    	{
    		Portfolio rec;
    	
    		ifstream r("Stocks list.bin", ios::binary);
    		while (r.read((char*)&rec, sizeof(rec)))
    		{
    			if(strcmp(rec.name_of_the_stock, x)==0)
    			{
    				return true;
				}
			}
			r.close();
			return false;
		}
		
		//checking if sector is available
		bool check_if_sector_is_avl(const char x[])
		{
			Portfolio rec;
			ifstream r("Stocks list.bin", ios::binary);
			
			while(r.read((char*)&rec, sizeof(rec)))
			{
				if(strcmp(x, rec.category)==0)
				{
					return true;
				}
			}
			r.close();
			return false;
		}
		
		//get total of every stocks
		double get_total_stock()
		{
			history h;
			double total_of_stocks = 0;
			ifstream r("Stock_history.bin", ios::binary);
			while (r.read((char*)&h, sizeof(h)))
			{
				total_of_stocks = total_of_stocks + (h.price * h.qty);
			}
			return total_of_stocks;
		}
		
		//get total of every sector
		double get_total_sector()
		{
			history h;
			double total_of_sector = 0;
			ifstream r("Stock_history.bin", ios::binary);
			while (r.read((char*)&h, sizeof(h)))
			{
				total_of_sector = total_of_sector + (h.price * h.qty);
			}
			return total_of_sector;
		}
		
		
		//add new stocks
		void add_stocks()
		{
			Portfolio ent;
			char temp_name_of_the_stock[21];
            double temp_price;
            double temp_brokerage;
            char temp_category[31];
            int temp_qty_bought;
            
			
			cout<<"\n[+] Enter the name of the stock: ";
			cin.getline(temp_name_of_the_stock, 21);
			if (isInt(temp_name_of_the_stock))
			{
				cout<<"!Invalid input numbers not accepted.";
				return;
			}
			else if (isempty(temp_name_of_the_stock))
			{
				cout<<"!Invalid name cannot be empty.";
				return;
			}
			else
			{
				strcpy(ent.name_of_the_stock, temp_name_of_the_stock);
			}
			
			cout<<"[+] Enter the actual price of the share: ";
			cin>>temp_price;
			cin.ignore();
			if (isnegative(temp_price))
			{
				cout<<"!Amount cannot be negative.";
				return;
			}
			else
			{
				ent.price = temp_price;
			}
			
			cout<<"[+] Enter the amount of brokerage you paid: ";
			cin>>temp_brokerage;
			cin.ignore();
			if (isnegative(temp_brokerage))
			{
				cout<<"!Amount cannot be negative.";
				return;
			}
			else
			{
				ent.brokerage = temp_brokerage;
			}
			
			cout<<"[+] Enter the category of the company's share you bought: ";
			cin.getline(temp_category, 31);
			if (isInt(temp_category))
			{
				cout<<"!Invalid input numbers not accepted.";
				return;
			}
			else if (isempty(temp_category))
			{
				cout<<"!Invalid name cannot be empty.";
				return;
			}
			else
			{
				strcpy(ent.category, temp_category);
			}
			
			cout<<"[+] Enter the quantity you bought: ";
			cin>>temp_qty_bought;
			cin.ignore();
			if (isnegative(temp_qty_bought))
			{
				cout<<"!Amount cannot be negative.";
				return;
			}
			else
			{
				ent.qty_bought = temp_qty_bought;
			}
			
			if(check_if_stock_is_avl(ent.name_of_the_stock))
			{
				update(ent);
			}
			else
			{
				ofstream write("Stocks list.bin", ios::app | ios::binary);
				write.write((char*)&ent, sizeof(ent));
			}
			save_hist(ent);
			cout<<"\n\n\033[31mStock named "<<ent.name_of_the_stock<<" quantitied at "<<ent.qty_bought<<" added successfully...\033[0m";
			
		}
		
		//display all stocks
		void display()
		{
			Portfolio e;
			ifstream read("Stocks list.bin", ios::binary);
			
			if (!read)
			{
				cout<<"\033[31m!No records available\033[0m";
			}
			
			else
			{
				while(read.read((char*)&e, sizeof(e)))
				{
					cout<<endl<<endl;
					cout<<fixed<<setprecision(2);
					cout<<"["<<left<<setw(21)<<"\033[31m"<<e.name_of_the_stock<<"\033[0m"<<right<<setw(21)<<"]"<<endl<<endl;
					cout<<"Price: "<<e.price<<endl;
					cout<<"Brokerage: "<<e.brokerage<<endl;
					cout<<"Category: "<<e.category<<endl;
					cout<<"QTY: "<<e.qty_bought<<endl<<endl;
					cout<<"\033[35m* Price refers to the average of the total. Check stock history for more info.\033[0m"<<endl;
					for (int i=1; i<=50; ++i)
					{
						cout<<"=";
					}
					cout<<endl<<endl;
				}
			}
		}
		
		
		//updating the qty of the same stock input
		void update(const Portfolio &e)
		{
			Portfolio rec;
			
			ifstream read("Stocks list.bin", ios::binary);
			ofstream write("Temp_stocks.bin", ios::binary | ios::app);
			while (read.read((char*)&rec, sizeof(rec)))
			{
				if (strcmp(rec.name_of_the_stock, e.name_of_the_stock)==0)
				{
					int total = rec.qty_bought + e.qty_bought;
					if(total > 0)
					{
						rec.price = (rec.price * rec.qty_bought + e.price * e.qty_bought)/total;
						rec.qty_bought = total;
						rec.brokerage += e.brokerage;
					}
				}
				write.write((char*)&rec, sizeof(rec));
		
			}
			read.close();
			write.close();
			remove("Stocks list.bin");
			rename("Temp_stocks.bin", "Stocks list.bin");
		}
		
		//check history of a particular stock
		void show_hist()
		{
			history h; 
			char n[21];
			int v = 1;
			
			cout<<"\n\nEnter name of the stock: ";
			cin.getline(n, 21);
			bool f = check_if_stock_is_avl(n);
			cout<<"\n";
			if (check_if_stock_is_avl(n))
			{
				ifstream r("Stock_history.bin", ios::binary);
				if(!r)
				{
					cout<<"\033[31m!No records available\033[0m";
				}
				if(!f)
				{
					cout<<"There's no stock named "<<n<<endl;
					return;
				}
				while(r.read((char*)&h, sizeof(h)))
				{
					if (strcmp(n, h.name)==0)
					{
						double t_v = 0;
						t_v = h.price * h.qty;
						for(int i=v; i<=v; i++)
						{
							cout<<"\033[35m"<<v<<"\033[0m"<<"....";
						}
						v++;
						cout<<"Bought at: "<<"\033[33m"<<h.price<<"\033[0m"<<endl;
						cout<<"   Quantity purchased: "<<"\033[33m"<<h.qty<<"\033[0m"<<endl;
						cout<<"   Total value: "<<"\033[33m"<<t_v<<"\033[0m"<<endl<<endl;
					}
				}
			}
			for(int i=1; i<=20; i++)
			{
				cout<<"=";
			}
		}
		
		//check user entered stock concentration
		void stock_concentration()
		{
			Portfolio p;
			history h;
			char name[21];
			double p_stock_total = 0, o_stock_total = 0;
			double percent, total;
			cout<<"\n\nEnter the stock name to check the total percentage: ";
			cin.getline(name, 21);
			cout<<endl<<endl;
			bool f = check_if_stock_is_avl(name);
			ifstream r("Stock_history.bin", ios::binary);
			if(!r)
			{
				cout<<"\033[31m!No records available\033[0m";
				return;
			}
			else
			{

				if(check_if_stock_is_avl(name))
				{
					while(r.read((char*)&h, sizeof(h)))
					{
						if(strcmp(name, h.name)==0)
						{
							p_stock_total = p_stock_total + (h.price * h.qty);
						}
						
						else
						{
							o_stock_total = o_stock_total + (h.price * h.qty);
						}
					}
					total = get_total_stock();
					cout<<fixed<<setprecision(2);
					percent = (p_stock_total/total)*100;
					//prints the percentage of the input stock
					cout<<"[[";
					for(int i=1; i<=percent; i++)
					{
						cout<<"\033[32m=\033[0m";
					}
					
					cout<<"]]"<<"\033[33m"<<"  "<<name<<" share  "<<percent<<"%"<<"\033[0m"<<endl<<endl;
					
					//prints the percent of other holdings
					double o_percent = (o_stock_total/total)*100;
					cout<<"[[";
					for(int i=1; i<=o_percent; i++)
					{
						cout<<"\033[32m=\033[0m";
					}
					
					cout<<"]]"<<"  "<<"\033[33mOther share  "<<o_percent<<"%\033[0m"<<endl;
				}
				else
				{
					cout<<"\033[31m!It seems there is no stock named \033[0m"<<"'"<<name<<"'";
				}
			}
		}
		
		//check concentration of user entered sector
		void sector_concentration()
		{
			history h;
			char name[31];
			cout<<"Enter the name of the sector: \033[33m(Eg.Oil Industry, Banking)\033[0m";
			cin.getline(name, 31);
			double sector_total = 0, o_total = 0;
			double percent, total;
			bool f = check_if_sector_is_avl(name);
			
			if (isInt(name))
			{
				cout<<"!Invalid input numbers not accepted.";
				return;
			}
			else if (isempty(name))
			{
				cout<<"!Invalid name cannot be empty.";
				return;
			}
			else
			{
				if (!f)
				{
					cout<<"\nSector named '" <<name<<"' not available"<<endl;
					return;
				}
			
				ifstream r("Stock_history.bin", ios::binary);
				if(!r)
				{
					cout<<"\033[31m!No records available\033[0m";
				}
				else
				{
				
					if(check_if_sector_is_avl(name))
					{
						while(r.read((char*)&h, sizeof(h)))
						{
							if(strcmp(name, h.sector)==0)
							{
								sector_total = sector_total + (h.qty * h.price);
							}
							
							else
							{
								o_total = o_total + (h.qty * h.price);
							}
						}
						
						total = get_total_sector();
						percent = (sector_total/total)*100;
						//prints the percentage of the input stock
						cout<<"[[";
						for(int i=1; i<=percent; i++)
						{
							cout<<"=";
						}
						
						cout<<"]]"<<"  "<<name<<" share  "<<percent<<"%"<<endl;
						
						//prints the percent of other holdings
						double o_percent = (o_total/total)*100;
						cout<<"[[";
						for(int i=1; i<=o_percent; i++)
						{
							cout<<"=";
						}
						
						cout<<"]]"<<"  "<<"Other share  "<<o_percent<<"%"<<endl;
					}
				}
			}
		}
		
		//get percent of every stock
		void get_per_e_s()
		{
			Portfolio p;
			history h;
			ifstream r1("Stocks list.bin", ios::binary);
			if(!r1)
			{
				cout<<"\n\033[31m!No records available\033[0m"<<endl;
				return;
			}
			cout<<fixed<<setprecision(2);
			cout<<"\n\n\t\t\t[Stock concentration is shown below]\n\n\n";
			while(r1.read((char*)&p, sizeof(p)))
			{
				double st_total = 0;
				ifstream r2("Stock_history.bin", ios::binary);
				while(r2.read((char*)&h, sizeof(h)))
				{
				
					if(strcmp(p.name_of_the_stock, h.name)==0)
					{
						st_total = st_total + (h.qty * h.price);
					}
				}
				r2.close();
				double total = get_total_stock();
				double per = (st_total/total)*100;
				cout<<"[+] [[";
				for(int i=1; i<=per; i++)
				{
					cout<<"\033[32m=\033[0m";
				}
				
				cout<<"]]"<<"\033[33m"<<"  "<<p.name_of_the_stock<<" share  "<<per<<"%"<<"\033[0m"<<endl<<endl;
			}
		}
		
		//sorting sector names (the reason of making this is, so that when printing percentage of sectors,
		//they never gets reapeted)
		void sort_name_sec()
		{
		    Portfolio p;
		    sort s;
		
			ofstream w1("Sector.bin", ios::binary);
		    w1.close();
		    ifstream r1("Stocks list.bin", ios::binary);
		    
		    while(r1.read((char*)&p, sizeof(p)))
		    {
		    	bool found = false;
		    	ifstream r2("Sector.bin", ios::binary);

		    	while(r2.read((char*)&s, sizeof(s)))
		    	{
		    		if(strcmp(p.category, s.sector)==0)
		    		{
		    			found = true;
		    			break;
					}
				}
				if(!found)
				{
					ofstream w2("Sector.bin",ios::binary | ios::app);
					strcpy(s.sector, p.category);
					w2.write((char*)&s, sizeof(s));
					w2.close();
				}
				r2.close();
			}
			r1.close();
		    
		}
		
		//get percent of every sector
		void get_per_e_sec()
		{
			
			sort p;
			history h;
			ifstream r1("Sector.bin", ios::binary);
			if (!r1)
			{
				cout<<"\n\033[31m!No records available\033[0m"<<endl;
				return;
			}
			cout<<fixed<<setprecision(2);
			cout<<"\n\n\t\t\t[Sector concentration is shown below]\n\n\n";
			while(r1.read((char*)&p, sizeof(p)))
			{
				double st_total = 0;
				ifstream r2("Stock_history.bin", ios::binary);
				while(r2.read((char*)&h, sizeof(h)))
				{
		
					if(strcmp(p.sector, h.sector)==0)
					{
						st_total = st_total + (h.qty * h.price);
					}
				}
				r2.close();
				double total = get_total_sector();
				double per = (st_total/total)*100;
				cout<<"[+] [[";
				for(int i=1; i<=per; i++)
				{
					cout<<"\033[32m=\033[0m";
				}
				
				cout<<"]]"<<"\033[33m"<<"  "<<p.sector<<" share  "<<per<<"%"<<"\033[0m"<<endl<<endl;
			}
		}
			
};


int main()
{
	class Stock_Manager s;
	int ch1, ch2;
	
	while(true)
	{
		cout<<"\n\n";
		cout<<"\t\t   \033[34mPORTFOLIO MANAGER\033[0m"<<endl;
		cout<<"\t============================================="<<endl;
		cout<<"\t|\033[36mBelow are the options available\033[0m            |"<<endl;
		cout<<"\t---------------------------------------------"<<endl;
		cout<<"\t| 1.Add Stocks"<<right<<setw(31)<<"|"<<endl;
		cout<<"\t|"<<right<<setw(44)<<"|"<<endl;
		cout<<"\t| 2.Display all Stocks"<<right<<setw(23)<<"|"<<endl;
		cout<<"\t|"<<right<<setw(44)<<"|"<<endl;
		cout<<"\t| 3.Show details of a Stock"<<right<<setw(18)<<"|"<<endl;
		cout<<"\t|"<<right<<setw(44)<<"|"<<endl;
		cout<<"\t| 4.Check percentage of a stock"<<right<<setw(14)<<"|"<<endl;
		cout<<"\t|"<<right<<setw(44)<<"|"<<endl;
		cout<<"\t| 5.Check percentage of a sector"<<right<<setw(13)<<"|"<<endl;
		cout<<"\t|"<<right<<setw(44)<<"|"<<endl;
		cout<<"\t| 6.Check total percentage of each stock"<<right<<setw(5)<<"|"<<endl;
		cout<<"\t|"<<right<<setw(44)<<"|"<<endl;
		cout<<"\t| 7.Check total percentage of each sector"<<right<<setw(4)<<"|"<<endl;
		cout<<"\t|"<<right<<setw(44)<<"|"<<endl;
		cout<<"\t| 8.Exit process"<<right<<setw(29)<<"|"<<endl;
		cout<<"\t|"<<right<<setw(44)<<"|"<<endl;
		cout<<"\t============================================="<<endl;
		cout<<"\n\033[32m[+]Enter your choice (1 - 8): \033[0m";
		cin>>ch1;
		cin.ignore();
		switch(ch1)
		{
			case 1:
				{
					cout<<"\n\t1.Get info about the process."<<endl;
					cout<<"\t2.Continue with adding stock."<<endl;
					cout<<"\n\033[32m[+]Enter your choice (1 - 2): \033[0m";
					cin>>ch2;
					cin.ignore();
					switch(ch2)
					{
						case 1:
							{
								cout<<"\n\033[33m>>This function adds new stocks to the file. Provide with the Stock name, price, qty, sector type, and the brokerage\n  amount.The string inputs are case sensitive i.e \033[0m";
								cout<<"\033[36m'Google'\033[0m"<<"\033[33m and \033[0m"<<"\033[36m'google'\033[0m"<<"\033[33m are not same.\033[0m"<<endl;
								for(int i = 1; i<=120; i++)
								{
									cout<<"=";
								}
							}
							break;
							
						case 2:
							{
								s.add_stocks();
							}
							break;
							
						default:
							{
								cout<<"\n\n\033[31m!Invalid input (Choose from 1-2)\033[0m";
							}
							break;
					}
					break;
				}
				
			case 2:
				{
					s.display();
				}
				break;
				
			case 3:
				{
					s.show_hist();
				}
				break;
				
			case 4:
				{
					s.stock_concentration();
				}
				break;
				
			case 5:
				{
					s.sector_concentration();
				}
				break;
			
			case 6:
				{
					s.get_per_e_s();
				}
				break;
				
			case 7:
				{
					s.sort_name_sec();
					s.get_per_e_sec();
				}
				break;

			case 8:
			{
				exit(1);
			}
			break;

			default:
			{
				cout<<"\n!Invalid choice choose between (1-8)"<<endl;
			}
			break;
		}
	}
}
