#include <iostream>
#include <string>

class Restaurant {
  std::string name;
  std::string category;
  double rating;
  std::string price;
  bool delivery;
};

int main() {
  Restaurant peter_luger;
  // Attributes
  peter_luger.name = "Peter Luger Steak House";
  peter_luger.category = "American";
  peter_luger.rating = 4.4;
  peter_luger.price = "$$$";
  peter_luger.delivery = false;

  Restaurant tgi;
  // Attributes 
  tgi.name = "T.G.I Fridays";
  tgi.category = "American";
  tgi.rating = 4.0;
  tgi.price = "$$$";
  tgi.delivery = true;

  Restaurant farm_house;
  // Attributes 
  farm_house.name = "Farm House";
  farm_house.category = "English";
  farm_house.rating = 4.5;
  farm_house.price = "$$$";
  farm_house.delivery = false;
}
