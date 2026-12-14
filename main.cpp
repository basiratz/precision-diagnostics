#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <string>
#include <cstdint>
#include <map>
#include <stdexcept>

struct Measurement{
    std::int64_t timestamp_ns;
    std::string sensor_id;
    double value;
};

std::vector<double> extract_values(const std::vector<Measurement>& measurements){
    std::vector<double> temp;
    temp.reserve(measurements.size());
    for(const Measurement& m : measurements){
        temp.push_back(m.value);
    }
    return temp;
}

double mean(const std::vector<double>& values){
    if(values.empty()){
        throw std::invalid_argument("mean: values must not be empty");
    }
    double sum = 0.0;
    for (double v : values)
    {
        sum += v;
    }
    return sum/values.size();
    
}

double minimum(const std::vector<double>& values){
     if(values.empty()){
        throw std::invalid_argument("minimum: values must not be empty");
    }
    auto it = std::min_element(values.begin(), values.end());
    return *it;
}

double maximum(const std::vector<double>& values){
    if(values.empty()){
        throw std::invalid_argument("maximum: values must not be empty");
    }
    auto it = std::max_element(values.begin(), values.end());
    return *it;
}
double stddev(const std::vector<double>& values){
    double m = mean(values);
    double sum_sq = 0.0;
    for(double v: values){
        double d = v-m;
        sum_sq += d*d;
    }
    return std::sqrt(sum_sq/values.size());

}

std::map<std::string, std::vector<Measurement>> group_by_sensor(const std::vector<Measurement>& measurement){
    std::map<std::string, std::vector<Measurement>> groups;
    for(const Measurement& m: measurement){
        groups[m.sensor_id].push_back(m);
    }
    return groups;
}

void print_readings(const std::vector<double>& values){
    for(const double v: values){
        std::cout<<"[ "<< v <<" ]\n";
    }
    std::cout<<"------------------------------------";
}

int main(){
    std::vector<Measurement> measurements = {
        {1000, "temp-01", 21.4},
        {2000, "temp-01", 21.5},
        {1000, "pressure-01", 101.2},
        {2000, "pressure-01", 103.2},
        {3000, "temp-01", 21.7},
        {4000, "temp-01", 21.4},
        {5000, "temp-01", 21.8},
        {2500, "pressure-01", 102.4},
        {3000, "pressure-01", 103.4},

    };
    std::map<std::string, std::vector<Measurement>> groups = group_by_sensor(measurements);

    try {
    std::vector<double> empty;
    std::cout << stddev(empty) << "\n";
} catch (const std::invalid_argument& e) {
    std::cout << "Error: " << e.what() << "\n";
   }

    // for(const auto& [sensor_id, readings] : groups){
    //     std::cout<<"----------Sensor Readings -----------\n";
    //     std::cout<< sensor_id << ": " << readings.size() <<" readings\n";
    //     std::vector<double> values = extract_values(readings);
    //     print_readings(values);
    //     std::cout<<"\nStatistics: \n";
    //     std::cout << "Mean: " << mean(values) << "\n";
    //     std::cout << "Maximum: " << maximum(values) << "\n";
    //     std::cout << "Minimum: " << minimum(values) << "\n";
    //     std::cout << "Standard Deviation: " << stddev(values) << "\n\n";
    // }


    return 0;
}