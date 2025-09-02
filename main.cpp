//COMSC-210 | Lab 3A | Rylan Der
//IDE Used: Visual Studio Code

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>

using namespace std;

struct Restaurant {
    string name;
    string address;
    bool isOpen;
    vector<int> ratings;
    vector<string> menu;
};

/**
 * Creates, populates, and returns a restaurant struct from either console or file input
 * @note Strings are not input verify; will not cause any errors, but may look weird
 * @param filename If specified, the name of the file used for file input
 * @return Populated restaurant struct
 */
Restaurant inputRestaurant(string fileName = "");

/**
 * Outputs restaurant information. Only displays average rating.
 * @param restaurant Restuarant to display info of
 */
void outputRestaurant(Restaurant restaurant);

/**
 * Outputs a line followed by an endl for formating purposes. Resets fill char before returning.
 * @param fillChar Character used as the line
 * @param length Number of characters used in the line
 */
void coutLine(char fillChar, int length);

int main() {
    //Populates four restaurant structs, then outputs them
    const int NUM_RESTAURANTS = 4;
    vector<Restaurant> restaurants(NUM_RESTAURANTS);
    for (Restaurant& restaurant : restaurants) {
        restaurant = inputRestaurant();
    }
    for (Restaurant restaurant : restaurants) {
        outputRestaurant(restaurant);
    }
}

void coutLine(char fillChar = '=', int length = 100) {
    //save current fill char
    char oldFillChar = cout.fill();
    //output a line using fillchar then reverts to old fill char
    cout << setfill(fillChar) << setw(length) << "" << endl << setfill(oldFillChar);
}

void outputRestaurant(Restaurant restaurant) {
    //calculate average rating; sets to -1 if there are no ratings
    double averageRating = 0;
    if (restaurant.ratings.size() > 0) {
        for(int rating : restaurant.ratings) {
        averageRating += rating;
        }
        averageRating /= restaurant.ratings.size();
    } else {
        averageRating = -1;
    }
    
    //output data
    cout << fixed << setprecision(1); 
    coutLine();
    cout << "Restaurant: " << restaurant.name << endl;
    coutLine();
    cout << "INFO: " << endl; 
    cout << "Address: " << restaurant.address << endl;
    if (restaurant.isOpen) {
        cout << "Status: Open!" << endl;
    } else {
        cout << "Status: Closed" << endl;
    }
    cout << "Rating: " << averageRating << "/5" << endl;
    coutLine();
    cout << "MENU: " << endl;
    for(string menuItem : restaurant.menu) {
        cout << "\t" << menuItem << endl;
    }
    coutLine();
}

Restaurant inputRestaurant(string fileName) {
    Restaurant restaurant;
    string input; //dummy var for non-string inputs
    int rating; //store ratings to range check before adding to ratings vector
    stringstream ss; //validate integer input
    ifstream infile;
    istream* s; //will point to either ifstream or cin if a file is specified as argument

    //assign istream pointer to input from file if specified
    //NOTE: file data is processed the same as console input
    if (fileName != "") {
        infile.open(fileName);
        if(!infile) {
            cout << "Error when inputting restaurant via file: invalid file name: \'" << fileName << "\'" << endl;
            throw ios_base::failure("File not found");
        }
        s = &infile;
    } else {
        s = &cin;
    }

    //input data into restaurant struct
    cout << "Enter restaurant name: " << endl;
    getline(*s, restaurant.name);
    cout << "Enter restaurant address: " << endl;
    getline(*s, restaurant.address);
    
    //input verify for bool
    do {
        cout << "Is the restaurant open? (Y/N)" << endl;
        getline(*s, input);
        if (input != "Y" && input != "N") 
            cout << "Error: enter either Y or N" << endl;
    } while (input != "Y" && input != "N");
    restaurant.isOpen = input == "Y" ? true : false;
    
    //input ratings until user quits w/ input verify for int & range
    do {
        cout << "Enter restaurant rating as an integer from 1 - 5. Type 'Q' to quit" << endl;
        ss.clear();
        getline(*s, input);
        ss.str(input);
        ss >> rating;
        if (!ss.fail()) {
            if (rating <= 5 && rating >= 1) {
                restaurant.ratings.push_back(rating);
            } else {
                cout << "Error: entered rating outside 1 - 5" << endl;
            }
        } else if (input != "Q") {
            cout << "Error: did not enter valid integer" << endl;
        } 
    } while (input != "Q");

    //input menu names until user quits
    do {
        cout << "Enter menu item name. Type 'Q' to quit" << endl;
        getline(*s, input);
        if (input != "Q") {
            restaurant.menu.push_back(input);
        }
    } while (input != "Q");

    if (infile.is_open()) {
        infile.close();
    }

    return restaurant;
}