
#include <fstream>
#include <iostream>
#include <string>

class adress
{
    std::string city_name{};
    std::string street_name{};
    int house_num{};
    int flat_num{};

public:

    adress(std::string city, std::string street, int house, int flat)
    {
        this->city_name = city;
        this->street_name = street;
        this->house_num = house;
        this->flat_num = flat;
    }

    std::string adress_to_string()
    {
        return this->city_name + ", " + this->street_name + ", " + std::to_string(this->house_num) + ", " + std::to_string(this->flat_num);
    }

    std::string get_city() 
    {
        return city_name;
    }
    std::string get_street()
    {
        return street_name;
    }
    int get_house()
    {
        return house_num;
    }
    int get_flat()
    {
        return flat_num;
    }
};

adress** read_from_file(std::ifstream& ifile, int num_of_adresses)
{

    adress** adreses = new adress * [num_of_adresses] {};
    for (int i = 0; i < num_of_adresses; i++)
    {

        std::string city{};
        std::string street{};
        std::string house_str{};
        std::string flat_str{};
        int house{};
        int flat{};

        std::getline(ifile >> std::ws, city);
        std::getline(ifile >> std::ws, street);
        std::getline(ifile >> std::ws, house_str);
        std::getline(ifile >> std::ws, flat_str);

        house = std::stoi(house_str);
        flat = std::stoi(flat_str);

        adreses[i] = new adress{ city, street, house, flat };
    }
    ifile.close();
    return adreses;
}

void output_to_file(std::ofstream& ofile, adress** adreses, int num_of_adresses)
{
    ofile << num_of_adresses << std::endl;
    for (int i = 0; i < num_of_adresses; ++i)
    {
        ofile << adreses[i]->adress_to_string() << std::endl;
    }
    ofile.close();
}

void sort(adress** adresses, int num_of_adresses)
{
    adress* tmp{};
    for (int i = 0; i < num_of_adresses - 1; ++i)
    {
        for (int j = 0; j < num_of_adresses - 1; ++j)
        {
            if (adresses[j]->get_city() > adresses[j + 1]->get_city())
            {
                tmp = adresses[j];
                adresses[j] = adresses[j + 1];
                adresses[j + 1] = tmp;
            }
        }
    }
}

void free_memory(adress** adreses, int num_of_adresses)
{
    for (int i = 0; i < num_of_adresses; i++) {
        delete adreses[i];
    }
    delete[] adreses;
}

int main()
{

    std::ifstream ifile("in.txt");
    std::ofstream ofile("out.txt");
    int num_of_adresses{};

    if (ifile.is_open())
    {
        ifile >> num_of_adresses;

        if (num_of_adresses > 0) {

            adress** adreses = read_from_file(ifile, num_of_adresses);
            
            sort(adreses, num_of_adresses);

            output_to_file(ofile, adreses, num_of_adresses);

            free_memory(adreses, num_of_adresses);
        }
        else
        {
            std::cout << "Wrong number of adresses!" << std::endl;
            ifile.close();
            ofile.close();
        }

    }

    return 0;
}


