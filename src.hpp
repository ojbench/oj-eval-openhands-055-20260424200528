#include <iostream>
#include <algorithm>
#include "base.hpp"

using namespace std;

// Date structure with operator overloads
struct date {
    int year, month, day;
    date() = default;
    date(int y, int m, int d) : year(y), month(m), day(d) {}
    
    // Stream input operator
    friend istream& operator>>(istream& in, date& d) {
        in >> d.year >> d.month >> d.day;
        return in;
    }
    
    // Less than operator (earlier date is "less than")
    // Assuming: 360 days per year, 12 months, 30 days per month
    bool operator<(const date& other) const {
        int days1 = year * 360 + month * 30 + day;
        int days2 = other.year * 360 + other.month * 30 + other.day;
        return days1 < days2;
    }
};

// Mail class - base class for all mail types
class mail : public object {
protected:
    string postmark;
    date send_date;
    date arrive_date;

public:
    mail() = default;
    
    mail(string _contain_, string _postmark_, date send_d, date arrive_d) 
        : object(_contain_), postmark(_postmark_), send_date(send_d), arrive_date(arrive_d) {}
    
    virtual void copy(object* o) override {
        contain = reinterpret_cast<mail*>(o)->contain;
        postmark = reinterpret_cast<mail*>(o)->postmark;
        send_date = reinterpret_cast<mail*>(o)->send_date;
        arrive_date = reinterpret_cast<mail*>(o)->arrive_date;
    }
    
    virtual string send_status(int y, int m, int d) override {
        return "not send";
    }
    
    virtual string type() override {
        return "no type";
    }
    
    virtual void print() override {
        object::print();
        cout << "[mail] postmark: " << postmark << endl;
    }
    
    virtual ~mail() {}
};

// Air mail class
class air_mail : public mail {
protected:
    string airlines;
    date take_off_date;
    date land_date;

public:
    air_mail() = default;
    
    air_mail(string _contain_, string _postmark_, date send_d, date arrive_d, 
             date take_off, date land, string _airline)
        : mail(_contain_, _postmark_, send_d, arrive_d),
          take_off_date(take_off), land_date(land), airlines(_airline) {}
    
    virtual void copy(object* o) override {
        air_mail* am = reinterpret_cast<air_mail*>(o);
        contain = am->contain;
        postmark = am->postmark;
        send_date = am->send_date;
        arrive_date = am->arrive_date;
        take_off_date = am->take_off_date;
        land_date = am->land_date;
        airlines = am->airlines;
    }
    
    virtual string send_status(int y, int m, int d) override {
        date query_date(y, m, d);
        if (query_date < send_date)
            return "mail not send";
        else if (query_date < take_off_date)
            return "wait in airport";
        else if (query_date < land_date)
            return "in flight";
        else if (query_date < arrive_date)
            return "already land";
        else
            return "already arrive";
    }
    
    virtual string type() override {
        return "air";
    }
    
    virtual void print() override {
        mail::print();
        cout << "[air] airlines: " << airlines << endl;
    }
    
    virtual ~air_mail() {}
};

// Train mail class
class train_mail : public mail {
protected:
    string* station_name;
    date* station_time;
    int len;

public:
    train_mail() : station_name(nullptr), station_time(nullptr), len(0) {}
    
    train_mail(string _contain_, string _postmark_, date send_d, date arrive_d, 
               string* sname, date* stime, int station_num)
        : mail(_contain_, _postmark_, send_d, arrive_d), len(station_num) {
        station_name = new string[len];
        station_time = new date[len];
        for (int i = 0; i < len; i++) {
            station_name[i] = sname[i];
            station_time[i] = stime[i];
        }
    }
    
    virtual void copy(object* o) override {
        train_mail* tm = reinterpret_cast<train_mail*>(o);
        contain = tm->contain;
        postmark = tm->postmark;
        send_date = tm->send_date;
        arrive_date = tm->arrive_date;
        
        // Clean up old arrays if they exist
        if (station_name != nullptr) delete[] station_name;
        if (station_time != nullptr) delete[] station_time;
        
        len = tm->len;
        station_name = new string[len];
        station_time = new date[len];
        for (int i = 0; i < len; i++) {
            station_name[i] = tm->station_name[i];
            station_time[i] = tm->station_time[i];
        }
    }
    
    virtual string send_status(int y, int m, int d) override {
        date query_date(y, m, d);
        if (query_date < send_date)
            return "mail not send";
        
        // Check if at a station
        for (int i = 0; i < len; i++) {
            if (!(query_date < station_time[i])) {
                if (i == len - 1) {
                    // At last station
                    if (query_date < arrive_date)
                        return "arrive at " + station_name[i];
                    else
                        return "already arrive";
                } else {
                    // Check if still at this station or moved to next
                    if (query_date < station_time[i + 1])
                        return "arrive at " + station_name[i];
                }
            } else {
                // Haven't reached this station yet
                if (i == 0)
                    return "on the train";
                else
                    return "on the train";
            }
        }
        
        // After all stations but before final arrival
        if (query_date < arrive_date)
            return "arrive at " + station_name[len - 1];
        else
            return "already arrive";
    }
    
    virtual string type() override {
        return "train";
    }
    
    virtual void print() override {
        mail::print();
        cout << "[train] station_num: " << len << endl;
    }
    
    virtual ~train_mail() {
        if (station_name != nullptr) delete[] station_name;
        if (station_time != nullptr) delete[] station_time;
    }
};

// Car mail class
class car_mail : public mail {
protected:
    int total_mile;
    string driver;

public:
    car_mail() = default;
    
    car_mail(string _contain_, string _postmark_, date send_d, date arrive_d, 
             int mile, string _driver)
        : mail(_contain_, _postmark_, send_d, arrive_d),
          total_mile(mile), driver(_driver) {}
    
    virtual void copy(object* o) override {
        car_mail* cm = reinterpret_cast<car_mail*>(o);
        contain = cm->contain;
        postmark = cm->postmark;
        send_date = cm->send_date;
        arrive_date = cm->arrive_date;
        total_mile = cm->total_mile;
        driver = cm->driver;
    }
    
    virtual string send_status(int y, int m, int d) override {
        date query_date(y, m, d);
        if (query_date < send_date)
            return "mail not send";
        else if (query_date < arrive_date) {
            // Calculate current mile
            // current_mile = (elapsed_time / total_time) * total_mile
            int elapsed_days = (y - send_date.year) * 360 + 
                              (m - send_date.month) * 30 + 
                              (d - send_date.day);
            int total_days = (arrive_date.year - send_date.year) * 360 + 
                            (arrive_date.month - send_date.month) * 30 + 
                            (arrive_date.day - send_date.day);
            
            double current_mile = (double)elapsed_days / (double)total_days * (double)total_mile;
            return to_string(current_mile);
        } else {
            return "already arrive";
        }
    }
    
    virtual string type() override {
        return "car";
    }
    
    virtual void print() override {
        mail::print();
        cout << "[car] driver_name: " << driver << endl;
    }
    
    virtual ~car_mail() {}
};

// Object swap function
void obj_swap(object*& lhs, object*& rhs) {
    object* temp = lhs;
    lhs = rhs;
    rhs = temp;
}
