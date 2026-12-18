#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <string>
#include <cstdint>
#include <map>
#include <stdexcept>
#include <fstream>
#include <sstream>

struct Measurement{
    std::int64_t timestamp_ns;
    std::string sensor_id;
    double value;
};

std::vector<double> extract_values(const std::vector<Measurement>& measurements);

double mean(const std::vector<double>& values);

double minimum(const std::vector<double>& values);

double maximum(const std::vector<double>& values);
double stddev(const std::vector<double>& values);

std::map<std::string, std::vector<Measurement>> group_by_sensor(const std::vector<Measurement>& measurement);

void print_readings(const std::vector<double>& values);

std::vector<std::string> split(const std::string& line, char delimeter);

double parse_double(const std::string& text);

std::int64_t parse_int64(const std::string& text);

std::string trim(const std::string& s);

Measurement parse_measurement_line(const std::string& line);

std::vector<Measurement> load_measurement(const std::string& path);

int main() {
    try {
        std::vector<Measurement> measurements =
            load_measurement("data/sample_measurements.csv");

        std::cout << "Loaded " << measurements.size() << " measurements\n\n";

        auto groups = group_by_sensor(measurements);

        for (const auto& [sensor_id, readings] : groups) {
            std::vector<double> values = extract_values(readings);

            std::cout << sensor_id << ": " << readings.size() << " readings\n";
            print_readings(values);
            std::cout << "  Mean:    " << mean(values)    << "\n";
            std::cout << "  Min:     " << minimum(values) << "\n";
            std::cout << "  Max:     " << maximum(values) << "\n";
            std::cout << "  Std dev: " << stddev(values)  << "\n\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}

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
    std::cout<<"------------------------------------\n";
}

std::vector<std::string> split(const std::string& line, char delimeter){
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string field;
    while(std::getline(ss, field, delimeter)){
        fields.push_back(field);
    }
    if(!line.empty() && line.back() == delimeter){
        fields.push_back("");
    }
    return fields;

}

double parse_double(const std::string& text){
    std::size_t pos = 0;
    double value = 0;
    try
    {
        value = std::stod(text, &pos);
    }
    catch(const std::exception& e)
    {
        throw std::invalid_argument("not a valid number: '"+text+"'");
    }
    
    if(pos != text.size()){
        throw std::invalid_argument("not a valid number: '"+text+"'");
    }
    if(!std::isfinite(value)){
        throw std::invalid_argument("not a valid number: '"+ text + "'");
    }
   
    return value;
}

std::int64_t parse_int64(const std::string& text){
    std::size_t pos = 0;
    std::int64_t value = 0;
    try{
        value = std::stoll(text, &pos);
    } catch (const std::out_of_range&){
        throw std::out_of_range("integer out of range: '" + text + "'");
    } catch (const std::invalid_argument&){
        throw std::invalid_argument("not a valid integer: '"+ text +"'");
    } 
    if(pos != text.size()){
        throw std::invalid_argument("not a valid integer: '"+ text +"'");
    }
    return value;
}

std::string trim(const std::string& s){
    auto first = s.find_first_not_of(" \t");
    if(first == std::string::npos){
        return "";  // empty or all whitespace
    } 
    auto last = s.find_last_not_of(" \t\r");
    std::size_t length = last - first + 1;

    return s.substr(first, length);
}

Measurement parse_measurement_line(const std::string& line){
   std::vector<std::string> fields = split(line, ',');
   if(fields.size() != 3){
    throw std::invalid_argument("expected 3 fields, got " + std::to_string(fields.size()));
   }

   for(std::string& s : fields){
    s = trim(s);
   }

   std::int64_t timestamp = parse_int64(fields[0]);
   double sensor_value = parse_double(fields[2]);

   if(fields[1].empty()){
    throw std::invalid_argument("A reading from no sensor is useless");
   }

   Measurement m;
   m.sensor_id = fields[1];
   m.timestamp_ns = timestamp;
   m.value = sensor_value;

   return m;
}

std::vector<Measurement> load_measurement(const std::string& path){
    std::ifstream file(path);
    if(!file.is_open()){
        throw std::runtime_error("can not open file " + path);
    }
    std::string line;
    std::getline(file, line);
    int line_number = 1;
    std::vector<Measurement> result;
    while (std::getline(file, line))
    {
        ++line_number;
        if(trim(line).empty()){
            continue;
        }
        try
        {
            Measurement m = parse_measurement_line(line);
            result.push_back(m);
        }
        catch(const std::exception& e)
        {
            throw std::runtime_error("line " + std::to_string(line_number) + " - " + e.what());
        }
             
    }
    return result;
}