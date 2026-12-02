/*
	STAY WITH ALPHA SDN BHD
	STAYCATION RESERVATION SYSTEM

	GROUP : A4CS2302B
	CSC 404 - PROGRAMMING II

	MEMBER : 
	1. AIMAN HAKIMI BIN AHMAD LUTFI
	2. MOHD HAFIZUDDIN BIN ROZALI
	3. MOHAMED MIRZA DURRANI BIN MOHAMED ZEINUDDIN
	4. MUHAMMAD ADIB ABADI BIN ROSAINIDA

*/


#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <iomanip>

using namespace std;

//==========================================================
// STRUCT DECLERATION
//==========================================================
struct reservation 
{
    int bookingID;
    char customerName[50];
    char phoneNumber[15];
    char icNumber [12];

    int stateChoice;
    int accommodationType;
    int accommodationChoice;
    int guest;

    char checkInDate[15];
    char checkOutDate[15];
    
	int numberOfNights;
    double totalPayment;
};

void mainMenu(reservation booking[], int &totalBooking); // Function to display what in Main Menu

void customerMenu(reservation booking[], int &totalBooking); // Function to display what in Customer Menu

void makeReservation(reservation booking[], int &totalBooking); // Function to make reservation

bool isLeapYear(int year); // Function to check leap year
int getDaysInMonth(int month, int year); // Function to get number of days in month
bool convertDate(char date[], int &day, int &month, int &year); // Function to separate date into day, month, year
int calculateNights(char checkInDate[], char checkOutDate[]); // Function to calculate number of nights

void searchReservation(reservation booking[], int totalBooking); // Function to search reservations detail
void updateReservation(reservation booking[], int totalBooking); // function to update reservation
void cancelReservation(reservation booking[], int &totalBooking); // Function to cancel reservation

void rewriteReservationData(reservation booking[], int totalBooking); // Function to rewrite data in .txt file

void chooseState(reservation booking[], int totalBooking); // Function to choose state for reservation
string displayState(int stateChoice); // Function to determine state state for reservation


void chooseAccommodation(reservation booking[], int totalBooking); // Function to choose acommodation type for reservation
string displayAccommodation(int stateChoice, int accommodationType); // Function to display acommodation type for reservation
bool isAccommodationAvailable(int stateChoice, int accommodationType); // Fuction to state available or not


void choosePackage(reservation booking[], int totalBooking); // Function to choose package
string displayPackage(int accommodationType, int packageChoice); // Function to display package selected

double calculatePayment(int accommodationType, int packageChoice); // Function to calculate base price for each package
int getGuestLimit(int accommodationType, int packageChoice); // Fuction to determine max customer for each package


void staffMenu(reservation booking[], int totalBooking); // Function to display what in Staff Menu
void viewAllReservations(reservation booking[], int totalBooking); // Function to view all reservation by staff
void generateReport(reservation booking[], int totalBooking); // Function to generate report


void saveReservationToFile(reservation booking); // Function to store data in text file
void loadReservation(reservation booking[], int &totalBooking);  // Function to store reservation that can be retrieve
void displayReservationDetails(reservation booking); // Function to display reservations details

//==========================================================
// MAIN MENU
//==========================================================
void mainMenu(reservation booking[], int &totalBooking)
{
    int choice;
	do
    {
        cout << "\n========================================";
        cout << "\n      STAY WITH ALPHA SDN BHD";
        cout << "\n========================================";
        cout << "\n1. Customer";
        cout << "\n2. Staff";
        cout << "\n3. Exit";
        cout << "\nEnter your choice : ";
        cin >> choice;

        if(choice == 1)
        {
            customerMenu(booking, totalBooking); // GO TO CUSTOMER MENU
        }
        else if(choice == 2)
        {
            staffMenu(booking, totalBooking); // GO TO STAFF MENU
        }
        else if(choice == 3)
        {
            cout << "\nThank you for using StayWithAlpha.";
        }
        else
        {
            cout << "\nInvalid choice!";
        }
    }while(choice != 3);
}

//==========================================================
// CUSTOMER MENU
//==========================================================
void customerMenu(reservation booking[], int &totalBooking)
{
    int choice;
	do{
        cout << "\n========== CUSTOMER MENU ==========";
        cout << "\n1. Make Reservation\t4. Cancel Reservation";
        cout << "\n2. Search Reservation\t5. Back to Main Menu";
        cout << "\n3. Update Reservation" << endl;
        cout << "\nEnter your choice : ";
        cin >> choice;

        if(choice == 1)
        {
            makeReservation(booking, totalBooking); // GO TO MAKE RESERVATION
        }
        else if(choice == 2)
        {
            searchReservation(booking, totalBooking); // GO TO SEARCH RESERVATION
        }
        else if(choice == 3)
        {
            updateReservation(booking, totalBooking); // GO TO UPDATE RESERVATION
        }
        else if(choice == 4)
        {
            cancelReservation(booking, totalBooking); // GO TO CANCEL RESERVATION
        }
        else if(choice == 5)
            cout << "\nReturning to Main Menu...\n";
        else
            cout << "\nInvalid choice!\n";

	}while(choice != 5);
}

//==========================================================
// 1. MAKE RESERVATION
//==========================================================
void makeReservation(reservation booking[], int &totalBooking)
{
    if(totalBooking == 0) // BOOKING ID AUTO GENERATE
	    booking[totalBooking].bookingID = 1001;
	else
	    booking[totalBooking].bookingID = booking[totalBooking - 1].bookingID + 1;
	
	cout << "\nBooking ID : " << booking[totalBooking].bookingID << endl;

    cout << "Enter Customer Name : ";
	cin.ignore();
	cin.getline(booking[totalBooking].customerName, 50);

    cout << "Enter Phone Number : ";
    cin >> booking[totalBooking].phoneNumber;

    cout << "Enter IC Number : ";
    cin >> booking[totalBooking].icNumber;
    
    do
	{
	    chooseState(booking, totalBooking); // GO TO CHOOSE STATE
	    chooseAccommodation(booking, totalBooking);	// GO TO CHOOSE ACCOMMODATION
	
	} while (booking[totalBooking].accommodationType == 6);

	choosePackage(booking, totalBooking); // GO TO CHOOSE PACKAGE
	
	cout << "Enter number of guest : ";
	cin >> booking[totalBooking].guest;

	int maxGuest = getGuestLimit(booking[totalBooking].accommodationType,booking[totalBooking].accommodationChoice); // DETERMINE LIMIT GUEST FOR EACH PACKAGE TYPE

	while (booking[totalBooking].guest < 1 || booking[totalBooking].guest > maxGuest) // IF GUEST MORE THAN LIMIT
	{
    	cout << "Invalid number of guest. This package allows 1 - " << maxGuest << " guest only: ";
    	cin >> booking[totalBooking].guest;
	}
	
	cout << "Enter check-in date (DD/MM/YYYY)  : ";
	cin >> booking[totalBooking].checkInDate;
	
	cout << "Enter check-out date (DD/MM/YYYY) : ";
	cin >> booking[totalBooking].checkOutDate;
	
	booking[totalBooking].numberOfNights = calculateNights(booking[totalBooking].checkInDate, booking[totalBooking].checkOutDate);
	
	while(booking[totalBooking].numberOfNights == -1 || booking[totalBooking].numberOfNights == -2)
	{
	    if(booking[totalBooking].numberOfNights == -1)
	        cout << "\nInvalid date format/date. Please use DD/MM/YYYY.\n";
	    else
	        cout << "\nCheck-out date must be after check-in date.\n";
	
	    cout << "Enter check-in date (DD/MM/YYYY)  : ";
	    cin >> booking[totalBooking].checkInDate;
	
	    cout << "Enter check-out date (DD/MM/YYYY) : ";
	    cin >> booking[totalBooking].checkOutDate;
	
	    booking[totalBooking].numberOfNights = calculateNights( booking[totalBooking].checkInDate, booking[totalBooking].checkOutDate );
	}
	
	cout << "Number of nights automatically calculated: " << booking[totalBooking].numberOfNights << " night(s)" << endl;
	
	double basePrice = 0, discount = 0, tax = 0, totalPayment = 0;
	
	basePrice = calculatePayment(booking[totalBooking].accommodationType,booking[totalBooking].accommodationChoice); // CALCULATE BASE PRICE

	double subTotal = basePrice * booking[totalBooking].numberOfNights; 
	
	if (subTotal >= 500)
	    discount = subTotal * 0.10;
	
	if (booking[totalBooking].guest >= 6)
	    discount = discount + (subTotal * 0.05);
	
	tax = (subTotal - discount) * 0.06;
	
	booking[totalBooking].totalPayment = subTotal - discount + tax; // CALCULATE TOTAL PRICE AFTER DISCOUNT AND TAX
	displayReservationDetails(booking[totalBooking]);
	
	char confirm;

	cout << "\nConfirm Reservation (Y/N): ";
	cin >> confirm;
	
	if (confirm == 'Y' || confirm == 'y')
	{
		saveReservationToFile(booking[totalBooking]); 
	    cout << "\nReservation successfully created!" << endl;
	    totalBooking++;
	}
	else
	    cout << "\nReservation cancelled." << endl;	
	cout << endl;
}


//==========================================================
// CHECK IF THE YEAR IS LEAP YEAR OR NOT
//==========================================================
bool isLeapYear(int year)
{
    if(year % 400 == 0)
        return true;
    else if(year % 100 == 0)
        return false;
    else if(year % 4 == 0)
        return true;
    else
        return false;
}

//==========================================================
// SET NUMBERS OF DAY FOR EACH MONTH
//==========================================================
int getDaysInMonth(int month, int year)
{
    if(month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12)
        return 31;
	else if(month == 4 || month == 6 || month == 9 || month == 11)
        return 30;
	else if(month == 2)
    {
        if(isLeapYear(year))
            return 29;
        else
            return 28;
    }
	return 0;
}

//==========================================================
// CONVERT DATE TO DAYS
//==========================================================
bool convertDate(char date[], int &day, int &month, int &year)
{
    if(strlen(date) != 10)
        return false;

    if(date[2] != '/' || date[5] != '/')
        return false;

    day = (date[0] - '0') * 10 + (date[1] - '0');
    month = (date[3] - '0') * 10 + (date[4] - '0');
    year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 + (date[8] - '0') * 10 + (date[9] - '0');

    if(month < 1 || month > 12)
        return false;

    if(day < 1 || day > getDaysInMonth(month, year))
        return false;

    return true;
}

//==========================================================
// CALCULATE TOTAL NIGHT
//==========================================================
int calculateNights(char checkInDate[], char checkOutDate[])
{
    int d1, m1, y1;
    int d2, m2, y2;

    if(convertDate(checkInDate, d1, m1, y1) == false)
        return -1;

    if(convertDate(checkOutDate, d2, m2, y2) == false)
        return -1;

    int totalDay1 = y1 * 365 + d1;
    int totalDay2 = y2 * 365 + d2;

    for(int i = 1; i < m1; i++)
        totalDay1 = totalDay1 + getDaysInMonth(i, y1);

    for(int i = 1; i < m2; i++)
        totalDay2 = totalDay2 + getDaysInMonth(i, y2);

    int nights = totalDay2 - totalDay1;

    if(nights < 1)
        return -2;

    return nights;
}


//==========================================================
// SAVE RESERVATION DETAILS INTO reservation.txt
//==========================================================
void saveReservationToFile(reservation booking)
{
    ofstream outData;
    ofstream dataFile;

    outData.open("reservation.txt", ios::app); // DISPLAY OUPUT IN RESERVATION.TXT
    dataFile.open("reservation_data.txt", ios::app); // READ DATA FROM RESERVATION_DATA.TXT

    outData << "========== RESERVATION DETAILS ==========" << endl;
    outData << "Booking ID       : " << booking.bookingID << endl;
    outData << "Customer Name    : " << booking.customerName << endl;
    outData << "Phone Number     : " << booking.phoneNumber << endl;
    outData << "IC Number        : " << booking.icNumber << endl;
    outData << "State            : " << displayState(booking.stateChoice) << endl;
	outData << "Accommodation    : " << displayAccommodation(booking.stateChoice,booking.accommodationType) << endl;
	outData << "Package          : " << displayPackage(booking.accommodationType, booking.accommodationChoice) << endl;
    outData << "Guest            : " << booking.guest << " guest" << endl;
    outData << "Check-in Date    : " << booking.checkInDate << endl;
    outData << "Check-out Date   : " << booking.checkOutDate << endl;
    outData << "Number of Nights : " << booking.numberOfNights << " night(s)" << endl;
    outData << "Total Payment    : RM " << booking.totalPayment << endl;
    outData << "=========================================" << endl << endl;
    
    dataFile << booking.bookingID << endl;
	dataFile << booking.customerName << endl;
	dataFile << booking.phoneNumber << endl;
	dataFile << booking.icNumber << endl;
	dataFile << booking.stateChoice << endl;
	dataFile << booking.accommodationType << endl;
	dataFile << booking.accommodationChoice << endl;
	dataFile << booking.guest << endl;
	dataFile << booking.checkInDate << endl;
	dataFile << booking.checkOutDate << endl;
	dataFile << booking.numberOfNights << endl;
	dataFile << booking.totalPayment << endl;

    outData.close();
    dataFile.close();
}

//==========================================================
// READ OLD RESERVATION DETAILS FROM RESERVATION_DATA.TXT
//==========================================================
void loadReservation(reservation booking[], int &totalBooking)
{
   	ifstream dataFile;

	dataFile.open("reservation_data.txt");

	if(dataFile.fail())
	{
    	return;
	}
	
	while(!dataFile.eof())
	{
	    dataFile >> booking[totalBooking].bookingID;
	    dataFile.ignore();
		dataFile.getline(booking[totalBooking].customerName, 50);
	    dataFile >> booking[totalBooking].phoneNumber;
	    dataFile >> booking[totalBooking].icNumber;
	    dataFile >> booking[totalBooking].stateChoice;
	    dataFile >> booking[totalBooking].accommodationType;
	    dataFile >> booking[totalBooking].accommodationChoice;
	    dataFile >> booking[totalBooking].guest;
	    dataFile >> booking[totalBooking].checkInDate;
	    dataFile >> booking[totalBooking].checkOutDate;
	    dataFile >> booking[totalBooking].numberOfNights;
	    dataFile >> booking[totalBooking].totalPayment;
	
	    if(dataFile)
	        totalBooking++;
	}	 
	dataFile.close();
}


//==========================================================
// DISPLAY RESERVATION DETAILS
//==========================================================
void displayReservationDetails(reservation booking)
{
    cout << "\n========== RESERVATION DETAILS ==========" << endl;
    cout << "Booking ID      : " << booking.bookingID << endl;
    cout << "Customer Name   : " << booking.customerName << endl;
    cout << "Phone Number    : " << booking.phoneNumber << endl;
    cout << "IC Number       : " << booking.icNumber << endl;
    cout << "State           : " << displayState(booking.stateChoice) << endl;
    cout << "Accommodation   : " << displayAccommodation(booking.stateChoice, booking.accommodationType) << endl;
    cout << "Package         : " << displayPackage(booking.accommodationType, booking.accommodationChoice) << endl;
    cout << "Guest           : " << booking.guest << " guest" << endl;
    cout << "Guest Limit     : " << getGuestLimit(booking.accommodationType, booking.accommodationChoice) << " guest" << endl;
    cout << "Check-in Date   : " << booking.checkInDate << endl;
    cout << "Check-out Date  : " << booking.checkOutDate << endl;
    cout << "Number of Nights: " << booking.numberOfNights << " night(s)" << endl;
    cout << "Total Payment   : RM" << booking.totalPayment << endl;
    cout << "=========================================" << endl;
}


//==========================================================
// CHOOSE STATE (1. MAKE RESERVATION)
//==========================================================
void chooseState(reservation booking[], int totalBooking)
{
    cout << endl;
    cout << "========== CHOOSE STATE ==========" << endl;
    cout << "1. Johor\t\t8. Perak" << endl;
    cout << "2. Kedah\t\t9. Perlis" << endl;
    cout << "3. Kelantan\t\t10. Sabah" << endl;
    cout << "4. Melaka\t\t11. Sarawak" << endl;
    cout << "5. Negeri Sembilan\t12. Selangor" << endl;
    cout << "6. Pahang\t\t13. Terengganu" << endl;
    cout << "7. Penang\t\t14. Kuala Lumpur" << endl;
	cout << endl;
    cout << "Enter state choice : ";
    cin >> booking[totalBooking].stateChoice;
    
    while (booking[totalBooking].stateChoice < 1 || booking[totalBooking].stateChoice > 14) // VALIDATION IF USER INPUT OTHER THAN IN DISPLAY
	{
		cout << "Invalid state choice. Please enter 1 - 14 only: ";
		cin >> booking[totalBooking].stateChoice;
	}
}

//==========================================================
// DISPLAY STATE (1. MAKE RESERVATION)
//==========================================================
string displayState(int stateChoice)
{
    if(stateChoice == 1)
        return "Johor";
    else if(stateChoice == 2)
        return "Kedah";
    else if(stateChoice == 3)
        return "Kelantan";
    else if(stateChoice == 4)
        return "Melaka";
    else if(stateChoice == 5)
        return "Negeri Sembilan";
    else if(stateChoice == 6)
        return "Pahang";
    else if(stateChoice == 7)
        return "Penang";
    else if(stateChoice == 8)
        return "Perak";
    else if(stateChoice == 9)
        return "Perlis";
    else if(stateChoice == 10)
        return "Sabah";
    else if(stateChoice == 11)
        return "Sarawak";
    else if(stateChoice == 12)
        return "Selangor";
    else if(stateChoice == 13)
        return "Terengganu";
    else if(stateChoice == 14)
        return "Kuala Lumpur";
    else
        return "Invalid State";
}


//==========================================================
// CHOOSE ACCOMMODATION (1. MAKE RESERVATION)
//==========================================================
void chooseAccommodation(reservation booking[], int totalBooking)
{
    cout << "\n========== ACCOMMODATION TYPE ==========" << endl;
    cout << "1. Hotel\t\t4. Homestay" << endl;
    cout << "2. Resort\t\t5. Glamping" << endl;
    cout << "3. Chalet\t\t6. Back to State Choice" << endl;

    cout << "\nEnter choice : ";
    cin >> booking[totalBooking].accommodationType;
    
    do
	{
	    if (booking[totalBooking].accommodationType < 1 || booking[totalBooking].accommodationType > 6) // IF USER CHOOSE OPTION NOT IN DISPLAY
	    {
	        cout << "Invalid accommodation type. Please enter 1 - 6 only: "; // If invalid accommodation
	        cin >> booking[totalBooking].accommodationType;
	    }
	    else if (booking[totalBooking].accommodationType != 6 && isAccommodationAvailable(booking[totalBooking].stateChoice,booking[totalBooking].accommodationType) == false)
	    {
	        cout << "\nSorry, this accommodation type is not available in this state." << endl; // IF THERE ARE NO ACCOMMODATION IN STATE SELECTED
	        cout << "Please choose another accommodation type: ";
	        cin >> booking[totalBooking].accommodationType;
	    }
	} while (booking[totalBooking].accommodationType < 1 || booking[totalBooking].accommodationType > 6 || booking[totalBooking].accommodationType != 6 &&
	         isAccommodationAvailable(booking[totalBooking].stateChoice,booking[totalBooking].accommodationType) == false);
	         				
	cout << endl;
}

//==========================================================
// DISPLAY ACCOMMODATION (1. MAKE RESERVATION)
//==========================================================
string displayAccommodation(int stateChoice, int accommodationType)
{
    string accommodationName[5] =
    {
        "Alpha Grand Hotel",
        "Alpha Beach Resort",
        "Alpha Nature Chalet",
        "Alpha Family Homestay",
        "Alpha Luxury Glamping"
    };

    string stateName = displayState(stateChoice);

    if(accommodationType >= 1 && accommodationType <= 5)
        return accommodationName[accommodationType - 1] + ", " + stateName; // TO DISPLAY FULL NAME OF THE ACCOMMODATIONS
    else
        return "Invalid Accommodation";
}

//==========================================================
// IS ACCOMMODATION AVAILABLE IN STATE SELECTED (1. MAKE RESERVATION)
//==========================================================
bool isAccommodationAvailable(int stateChoice, int accommodationType)
{
    // 1 = Hotel, 4 = Homestay
    // Semua negeri ada Hotel dan Homestay
    if (accommodationType == 1 || accommodationType == 4)
        return true;

    // 2 = Resort
    if (accommodationType == 2)
    {
        if (stateChoice == 1 || stateChoice == 2 || stateChoice == 7 ||
            stateChoice == 8 || stateChoice == 6 || stateChoice == 13 ||
            stateChoice == 10 || stateChoice == 11)
            return true;
    }

    // 3 = Chalet
    if (accommodationType == 3)
    {
        if (stateChoice == 2 || stateChoice == 8 || stateChoice == 6 ||
            stateChoice == 3 || stateChoice == 13 ||
            stateChoice == 10 || stateChoice == 11)
            return true;
    }

    // 5 = Glamping
    if (accommodationType == 5)
    {
        if (stateChoice == 8 || stateChoice == 6 || stateChoice == 1 ||
            stateChoice == 10 || stateChoice == 11)
            return true;
    }

    return false;
}


//==========================================================
// CHOOSE PACKAGE (1. MAKE RESERVATION)
//==========================================================
void choosePackage(reservation booking[], int totalBooking)
{
    cout << "\n========== CHOOSE PACKAGE ==========" << endl;

    if (booking[totalBooking].accommodationType == 1)
    {
        cout << "1. Standard Room" << endl;
        cout << "2. Deluxe Room" << endl;
        cout << "3. Family Suite" << endl;
    }
    else if (booking[totalBooking].accommodationType == 2)
    {
        cout << "1. Beach View" << endl;
        cout << "2. Sea View" << endl;
        cout << "3. Private Villa" << endl;
    }
    else if (booking[totalBooking].accommodationType == 3)
    {
        cout << "1. Basic Chalet" << endl;
        cout << "2. Family Chalet" << endl;
        cout << "3. Lake View Chalet" << endl;
    }
    else if (booking[totalBooking].accommodationType == 4)
    {
        cout << "1. Small Homestay" << endl;
        cout << "2. Medium Homestay" << endl;
        cout << "3. Big Homestay" << endl;
    }
    else if (booking[totalBooking].accommodationType == 5)
    {
        cout << "1. Basic Tent" << endl;
        cout << "2. Couple Tent" << endl;
        cout << "3. Premium Dome" << endl;
    }

    cout << "Enter package choice : ";
    cin >> booking[totalBooking].accommodationChoice;

    while (booking[totalBooking].accommodationChoice < 1 || booking[totalBooking].accommodationChoice > 3) // IF USER INPUT CHOICE NOT IN DISPLAY
    {
        cout << "Invalid package choice. Please enter 1 - 3 only: ";
        cin >> booking[totalBooking].accommodationChoice;
    }
    cout << endl;
}

//==========================================================
// DISPLAY PACKAGE (1. MAKE RESERVATION)
//==========================================================
string displayPackage(int accommodationType, int packageChoice)
{
    if (accommodationType == 1)
    {
        if (packageChoice == 1) 
			return "Standard Room";
        else if (packageChoice == 2) 
			return "Deluxe Room";
        else 
			return "Family Suite";
    }
    else if (accommodationType == 2)
    {
        if (packageChoice == 1) 
			return "Beach View";
        else if (packageChoice == 2) 
			return "Sea View";
        else 
			return "Private Villa";
    }
    else if (accommodationType == 3)
    {
        if (packageChoice == 1) 
			return "Basic Chalet";
        else if (packageChoice == 2) 
			return "Family Chalet";
        else 
			return "Lake View Chalet";
    }
    else if (accommodationType == 4)
    {
        if (packageChoice == 1) 
			return "Small Homestay";
        else if (packageChoice == 2) 
			return "Medium Homestay";
        else 
			return "Big Homestay";
    }
    else if (accommodationType == 5)
    {
        if (packageChoice == 1) 
			return "Basic Tent";
        else if (packageChoice == 2) 
			return "Couple Tent";
        else 
			return "Premium Dome";
    }
    return "Invalid Package";
}


//==========================================================
// CALCULATE PAYMENT (1. MAKE RESERVATION)
//==========================================================
double calculatePayment(int accommodationType, int packageChoice)
{
    double price = 0;

    if (accommodationType == 1) // Hotel
    {
        if (packageChoice == 1)
            price = 150;
        else if (packageChoice == 2)
            price = 250;
        else
            price = 350;
    }
    else if (accommodationType == 2) // Resort
    {
        if (packageChoice == 1)
            price = 250;
        else if (packageChoice == 2)
            price = 400;
        else
            price = 600;
    }
    else if (accommodationType == 3) // Chalet
    {
        if (packageChoice == 1)
            price = 180;
        else if (packageChoice == 2)
            price = 280;
        else
            price = 400;
    }
    else if (accommodationType == 4) // Homestay
    {
        if (packageChoice == 1)
            price = 200;
        else if (packageChoice == 2)
            price = 350;
        else
            price = 500;
    }
    else if (accommodationType == 5) // Glamping
    {
        if (packageChoice == 1)
            price = 220;
        else if (packageChoice == 2)
            price = 380;
        else
            price = 550;
    }

    return price;
}

//==========================================================
// DETERMINE MAX GUEST IN EACH PACKAGE (1. MAKE RESERVATION)
//==========================================================
int getGuestLimit(int accommodationType, int packageChoice)
{
    if (accommodationType == 1) // Hotel
    {
        if (packageChoice == 1) 
			return 2;
        else if (packageChoice == 2) 
			return 4;
        else 
			return 6;
    }
    else if (accommodationType == 2) // Resort
    {
        if (packageChoice == 1) 
			return 2;
        else if (packageChoice == 2) 
			return 4;
        else 
			return 8;
    }
    else if (accommodationType == 3) // Chalet
    {
        if (packageChoice == 1) 
			return 2;
        else if (packageChoice == 2) 
			return 5;
        else 
			return 8;
    }
    else if (accommodationType == 4) // Homestay
    {
        if (packageChoice == 1) 
			return 4;
        else if (packageChoice == 2) 
			return 8;
        else 
			return 12;
    }
    else // Glamping
    {
        if (packageChoice == 1) 
			return 2;
        else if (packageChoice == 2) 
			return 4;
        else 
		return 6;
    }
}

//==========================================================
// UPDATE RESERVATION (3. UPDATE RESERVATION)
//==========================================================
void updateReservation(reservation booking[], int totalBooking)
{
    int bookingID;
    bool found = false;
    int confirm;

    cout << "\nEnter Booking ID to update : ";
    cin >> bookingID;

    for(int i = 0; i < totalBooking; i++)
    {
        if(booking[i].bookingID == bookingID)
        {
            found = true;
            reservation oldBooking = booking[i];

            cout << "\nReservation found.\n";
            displayReservationDetails(booking[i]);

            cout << "\nEnter new phone number : ";
			cin >> booking[i].phoneNumber;
			
			while(strlen(booking[i].phoneNumber) < 10 || strlen(booking[i].phoneNumber) > 11) // TO MAKE SURE PHONE NUMBER ONLY 10/11 DIGIT
			{
			    cout << "Invalid phone number. Enter again : ";
			    cin >> booking[i].phoneNumber;
			}

            cout << "Enter new check-in date : ";
            cin >> booking[i].checkInDate;

            cout << "Enter new check-out date : ";
            cin >> booking[i].checkOutDate;
            
            booking[i].numberOfNights = calculateNights( booking[i].checkInDate, booking[i].checkOutDate );
		
			while(booking[i].numberOfNights == -1 || booking[i].numberOfNights == -2)
			{
			    if(booking[i].numberOfNights == -1)
			        cout << "\nInvalid date format/date. Please use DD/MM/YYYY.\n";
			    else
			        cout << "\nCheck-out date must be after check-in date.\n";
			
			    cout << "Enter new check-in date : ";
			    cin >> booking[i].checkInDate;
			
			    cout << "Enter new check-out date : ";
			    cin >> booking[i].checkOutDate;
			
			    booking[i].numberOfNights = calculateNights( booking[i].checkInDate, booking[i].checkOutDate );
			}
            
            cout << "Enter new number of guest : ";
			cin >> booking[i].guest;
			
			int maxGuest = getGuestLimit(booking[i].accommodationType, booking[i].accommodationChoice);
			
			while(booking[i].guest < 1 || booking[i].guest > maxGuest)
			{
			    cout << "Invalid number of guest. This package allows 1 - " << maxGuest << " guest only: ";
			    cin >> booking[i].guest;
			}
			
			double basePrice = 0, discount = 0, tax = 0, subTotal = 0;
			
			basePrice = calculatePayment(booking[i].accommodationType,booking[i].accommodationChoice);
			
			subTotal = basePrice * booking[i].numberOfNights;
			
			if(subTotal >= 500)
			    discount = subTotal * 0.10;
			
			if(booking[i].guest >= 6)
			    discount = discount + (subTotal * 0.05);
			
			tax = (subTotal - discount) * 0.06;
			
			booking[i].totalPayment = subTotal - discount + tax;

            cout << "\nSave changes?\n";
			cout << "1. Yes\n";
			cout << "2. No\n";
			cout << "Enter choice: ";
			cin >> confirm;
			
			while(confirm != 1 && confirm != 2)
			{
			    cout << "Invalid choice. Enter 1 or 2 only: ";
			    cin >> confirm;
			}
			
			if(confirm == 1)
			{
			    cout << "\nReservation updated successfully.\n";
			    cout << "\nUpdated Reservation Details:\n";
			
			    displayReservationDetails(booking[i]);
			
			    rewriteReservationData(booking, totalBooking); // REWRITE NEW DATA IN RESERVATION_DATA.TXT
			}
			else
			{
			    booking[i] = oldBooking;		
				cout << "\nUpdate cancelled.\n";
			}
            break;
        }
    }

    if(found == false)
    {
        cout << "\nBooking ID not found.\n";
    }
}

//==========================================================
// CANCEL RESERVATION (4. CANCEL RESERVATION)
//==========================================================
void cancelReservation(reservation booking[], int &totalBooking)
{
    int bookingID;
    bool found = false;
	int confirm;
    cout << "\nEnter Booking ID to cancel : ";
    cin >> bookingID;
    
    for(int i = 0; i < totalBooking; i++)
	{
	    if(booking[i].bookingID == bookingID)
	    {
	        found = true;
	        	
	        cout << "\nReservation found.\n";
			displayReservationDetails(booking[i]);
			
			cout << "\nAre you sure you want to cancel this reservation?\n";
			cout << "1. Yes\n";
			cout << "2. No\n";
			cout << "Enter choice: ";
			cin >> confirm;
			
			while(confirm != 1 && confirm != 2)
			{
			    cout << "Invalid choice. Enter 1 or 2 only: ";
			    cin >> confirm;
			}
			
			if(confirm == 2)
			{
			    cout << "\nCancel reservation stopped.\n";
			    return;
			}
	        
	        if(confirm == 1)
			{
			    for(int j = i; j < totalBooking - 1; j++)
			    {
			        booking[j] = booking[j + 1];
			    }
			
			    totalBooking--;
			
			    cout << "\nReservation cancelled successfully.\n";
			    rewriteReservationData(booking, totalBooking); // REWRITE NEW DATA IN RESERVATON_DATA.TXT
			}
			break;
		}
	}
	if(found == false)
		cout << "\nBooking ID not found.\n";
}

//==========================================================
// REWRITE RESERVATION THAT BEEN CANCELED (4. CANCEL RESERVATION)
//==========================================================
void rewriteReservationData(reservation booking[], int totalBooking)
{
    ofstream dataFile;

    dataFile.open("reservation_data.txt");

    for(int i = 0; i < totalBooking; i++)
    {
        dataFile << booking[i].bookingID << endl;
        dataFile << booking[i].customerName << endl;
        dataFile << booking[i].phoneNumber << endl;
        dataFile << booking[i].icNumber << endl;
        dataFile << booking[i].stateChoice << endl;
        dataFile << booking[i].accommodationType << endl;
        dataFile << booking[i].accommodationChoice << endl;
        dataFile << booking[i].guest << endl;
        dataFile << booking[i].checkInDate << endl;
        dataFile << booking[i].checkOutDate << endl;
        dataFile << booking[i].numberOfNights << endl;
        dataFile << booking[i].totalPayment << endl;
    }

    dataFile.close();
}


//==========================================================
// STAFF MENU
//==========================================================
void staffMenu(reservation booking[], int totalBooking)
{
    int choice;
    do
    {
        cout << "\n========== STAFF MENU ==========";
        cout << "\n1. View All Reservations";
        cout << "\n2. Search Reservation";
        cout << "\n3. Generate Report";
        cout << "\n4. Back to Main Menu";
        cout << "\nEnter your choice : ";
        cin >> choice;

        if(choice == 1)
        {
            viewAllReservations(booking, totalBooking); // GO TO VIEW ALL RESERVATION
        }
        else if(choice == 2)
        {
            searchReservation(booking, totalBooking); // GO TO SEARCH RESERVATION
        }
        else if(choice == 3)
        {
            generateReport(booking, totalBooking); // GENERATE REPORT
        }
        else if(choice == 4)
            cout << "\nReturning to Main Menu...\n";
        else
            cout << "\nInvalid choice!\n";

    }while(choice != 4);
}


//==========================================================
// VIEW ALL RESERVATION (1. VIEW ALL RESERVATION)
//==========================================================
void viewAllReservations(reservation booking[], int totalBooking)
{
    if(totalBooking == 0)
    {
        cout << "\nNo reservation found.\n";
    }
    else
    {
        for(int i = 0; i < totalBooking; i++)
        {
            displayReservationDetails(booking[i]); // DISPLAY ALL RESERVATION
        }
    }
}

//==========================================================
// SEARCH RESERVATION (CUSTOMER & STAFF USE SAME FUNCTION TO SEARCH)
//==========================================================
void searchReservation(reservation booking[], int totalBooking)
{
    int searchID;
    bool found = false;

    cout << "\nEnter Booking ID to search: ";
    cin >> searchID;

    for(int i = 0; i < totalBooking; i++)
    {
        if(booking[i].bookingID == searchID)
        {
            displayReservationDetails(booking[i]);
            found = true;
            break;
        }
    }

    if(found == false)
    {
        cout << "\nReservation not found.\n";
    }
}

//==========================================================
// GENERATE REPORT (3. GENERATE REPORT)
//==========================================================
void generateReport(reservation booking[], int totalBooking)
{
    double grandTotal = 0;
	int hotelCount = 0, resortCount = 0, chaletCount = 0, homestayCount = 0, glampingCount = 0;
	double *ptrGrandTotal = &grandTotal;
	int stateCount[15] = {0};

	ofstream reportFile;
	reportFile.open("report.txt"); // TO DISPLAY IN REPORT.TXT
	cout << fixed << setprecision(2);
	reportFile << fixed << setprecision(2);

    if(totalBooking == 0)
    {
        cout << "\nNo reservation found. Report cannot be generated.\n";
    }
    else
    {
        cout << "\n================================================================" << endl;
		cout << "                  STAY WITH ALPHA SDN BHD                   " << endl;
		cout << "                     RESERVATION REPORT                     " << endl;
		cout << "================================================================" << endl;
        
		reportFile << "================================================================" << endl;
		reportFile << "                  STAY WITH ALPHA SDN BHD                   " << endl;
		reportFile << "                     RESERVATION REPORT                     " << endl;
		reportFile << "================================================================" << endl << endl;
        
        
        for(int i = 0; i < totalBooking; i++)
        {
            *ptrGrandTotal += booking[i].totalPayment;
            stateCount[booking[i].stateChoice]++;
            
            if(booking[i].accommodationType == 1)
		    	hotelCount++;
			else if(booking[i].accommodationType == 2)
		    	resortCount++;
			else if(booking[i].accommodationType == 3)
			    chaletCount++;
			else if(booking[i].accommodationType == 4)
			    homestayCount++;
			else if(booking[i].accommodationType == 5)
			    glampingCount++;
		}
		
		string mostPopular = "Hotel";
		int highestCount = hotelCount;
		
		if(resortCount > highestCount)
		{
		    highestCount = resortCount;
		    mostPopular = "Resort";
		}
		if(chaletCount > highestCount)
		{
		    highestCount = chaletCount;
		    mostPopular = "Chalet";
		}
		if(homestayCount > highestCount)
		{
		    highestCount = homestayCount;
		    mostPopular = "Homestay";
		}
		if(glampingCount > highestCount)
		{
		    highestCount = glampingCount;
		    mostPopular = "Glamping";
		}
		
		string lessPopular = "";
		int lowestCount = 9999;
		
		if(hotelCount > 0 && hotelCount < lowestCount)
		{
		    lowestCount = hotelCount;
		    lessPopular = "Hotel";
		}
		if(resortCount > 0 && resortCount < lowestCount)
		{
		    lowestCount = resortCount;
		    lessPopular = "Resort";
		}
		if(chaletCount > 0 && chaletCount < lowestCount)
		{
		    lowestCount = chaletCount;
		    lessPopular = "Chalet";
		}
		if(homestayCount > 0 && homestayCount < lowestCount)
		{
		    lowestCount = homestayCount;
		    lessPopular = "Homestay";
		}
		if(glampingCount > 0 && glampingCount < lowestCount)
		{
		    lowestCount = glampingCount;
		    lessPopular = "Glamping";
		}
		
		cout << left;
		reportFile << left;
		
		cout << setw(35) << "PERFORMANCE SUMMARY" << "     ACCOMMODATION PERFORMANCE" << endl;
		cout << "Total Reservations : " + to_string(totalBooking) << "\t\tMost Booked  : " << mostPopular << endl;
		cout << "Total Sales        : RM" << grandTotal << "\t\tLess Booked  : " << lessPopular << endl;
		
		cout << endl;
		
		reportFile << setw(35) << "PERFORMANCE SUMMARY" << "     ACCOMMODATION PERFORMANCE" << endl;
		reportFile << "Total Reservations : " + to_string(totalBooking) << "\t\tMost Booked  : " << mostPopular << endl;
		reportFile << "Total Sales        : RM" << grandTotal << "\t\tLess Booked  : " << lessPopular << endl;
		
		reportFile << endl;

		cout << "Accommodation Booking Count" << endl;
		cout << "---------------------------" << endl;
		cout << "Hotel    : " << hotelCount << " booking(s)" << endl;
		cout << "Resort   : " << resortCount << " booking(s)" << endl;
		cout << "Chalet   : " << chaletCount << " booking(s)" << endl;
		cout << "Homestay : " << homestayCount << " booking(s)" << endl;
		cout << "Glamping : " << glampingCount << " booking(s)" << endl;
		cout << endl;
		
		reportFile << "Accommodation Booking Count" << endl;
		reportFile << "---------------------------" << endl;
		reportFile << "Hotel    : " << hotelCount << " booking(s)" << endl;
		reportFile << "Resort   : " << resortCount << " booking(s)" << endl;
		reportFile << "Chalet   : " << chaletCount << " booking(s)" << endl;
		reportFile << "Homestay : " << homestayCount << " booking(s)" << endl;
		reportFile << "Glamping : " << glampingCount << " booking(s)" << endl;
		reportFile << endl;
		
		cout << "\nState Booking Performance" << endl;
		cout << "-------------------------" << endl;
		
			reportFile << "\nState Booking Performance" << endl;
		reportFile << "-------------------------" << endl;
		
		for(int i = 1; i <= 14; i++)
		{
		    cout << setw(18) << displayState(i)
		         << ": " << stateCount[i] << " booking(s)" << endl;
		
		    reportFile << setw(18) << displayState(i)
		               << ": " << stateCount[i] << " booking(s)" << endl;
		}
		
		cout << "\n================================================================" << endl;
		reportFile << "\n================================================================" << endl;
    }
    reportFile.close();
}

 	
//==========================================================
// INT MAIN 
//==========================================================
int main()
{
    reservation booking[1000];
    int totalBooking = 0;

	loadReservation(booking, totalBooking);
    mainMenu(booking, totalBooking);

    return 0;
}


