#include <iostream>
#include <algorithm>
#include <list>
#include <vector>
#include <fstream>
#include <sstream>
#include <unordered_set>
#include <set>

//12вариант

double average(size_t* grades) {
    double sum = 0;
    for (size_t i = 0; i<4;i++) {
        sum+=grades[i];
    }
    return (sum/4);
}
class Student {
private:
    std::string name;
    std::string group;
    size_t number;
    size_t* grades;
public:
    Student() {
        grades = new size_t[4];
    }
    ~Student() {
        delete[] grades;
    }
    Student(const std::string& name,const std::string& group,const size_t& num,const size_t* gr) {
        this->name = name;
        this->group=group;
        number = num;
        grades = new size_t[4];
        std::copy(gr,gr+4,grades);
    }
    Student(const Student& oth) {
        grades = new size_t[4];
        name = oth.name;
        group = oth.group;
        number = oth.number;
        std::copy(oth.grades,oth.grades+4,grades);
    }
    Student(Student&& oth) noexcept{
        grades = oth.grades;
        name = oth.name;
        group = oth.group;
        number = oth.number;
        oth.grades = nullptr;
    }
    Student& operator=(const Student& oth) {
        if (this==&oth) {
            return *this;
        }
        delete[] grades;
        grades = new size_t[4];
        name = oth.name;
        group = oth.group;
        number = oth.number;
        std::copy(oth.grades,oth.grades+4,grades);
        return *this;
    }
    Student& operator=(Student&& oth) noexcept{
        if (this==&oth) {
            return *this;
        }
        delete[] grades;
        name = oth.name;
        group = oth.group;
        number = oth.number;
        grades = oth.grades;
        oth.grades = nullptr;
        return *this;
    }
    void print() {
        std::cout << name <<'\n';
    }
    bool operator<(const Student& oth) const{
        double avg1 = average(this->grades);
        double avg2 = average(oth.grades);
        if (avg1!=avg2) {
            return avg1 < avg2;
        }
        return name<oth.name;
    }
    bool operator==(const Student &oth) const {
        return name==oth.name && group==oth.group && number==oth.number
        && grades[0]== oth.grades[0] && grades[1]== oth.grades[1] && grades[2]== oth.grades[2]
        && grades[3]== oth.grades[3];
    }
    friend std::ostream& operator<<(std::ostream& os, const Student& st) {
        os << st.name << " " << st.group << " " << st.number;
        for (size_t i = 0; i < 4; i++) {
            os << " " << st.grades[i];
        }
        return os;
    }
    friend struct StudentHasher;
};
struct StudentHasher {
    std::hash<std::string> nm_hash;
    std::hash<std::string> gr_hash;
    std::hash<size_t> num_hash;         // для оценок хэшер выведет то же число
    size_t operator()(const Student& oth) const {
        const size_t coef = 103141;
        return coef*coef*coef*nm_hash(oth.name)+coef*coef*gr_hash(oth.group)
        +coef*num_hash(oth.number) + (coef*coef*coef*oth.grades[0] + coef*coef*oth.grades[1]
            + coef*oth.grades[2] + oth.grades[3]);
    }
};
int main() {
    std::ifstream fin("input.txt");
    std::string line,name,group;
    size_t number;
    size_t grades[4];
    std::list<Student> list_of_st;
    if (fin.is_open()) {
        while (std::getline(fin,line)) {
            std::stringstream str(line);
            str >> name >> group >> number >> grades[0] >> grades[1] >> grades[2] >> grades[3];
            list_of_st.push_back(Student(name,group,number,grades));
        }
    }

    fin.close();

    std::ofstream fout("output.txt");
    if (fout.is_open()) {
        for (auto n:list_of_st) {
            fout<<n<<'\n';
        }
        fout<<'\n';
        fout<<"---Список после сортировки по среднему баллу---";
        fout<<'\n'<<'\n';
        list_of_st.sort();
        for (auto n:list_of_st) {
            fout<<n<<'\n';
        }
        std::vector<Student> VecStudent(list_of_st.size());
        std::copy(list_of_st.begin(),list_of_st.end(),VecStudent.begin());
        fout<<'\n';
        fout<<"---Скопированный контейнер(вектор)---";
        fout<<'\n'<<'\n';
        for (auto n:VecStudent) {
            fout<<n<<'\n';
        }
        std::unordered_set<Student,StudentHasher> un_set(VecStudent.begin(),VecStudent.end());
        fout<<'\n';
        fout<<"---Скопированный контейнер(un_set)---";
        fout<<'\n'<<'\n';
        for (auto n:un_set) {
            fout<<n<<'\n';
        }

        std::set<Student> st_set(VecStudent.begin(),VecStudent.end());
        fout<<'\n';
        fout<<"---Скопированный контейнер(set)---";
        fout<<'\n'<<'\n';
        for (auto n:st_set) {
            fout<<n<<'\n';
        }
    }


}