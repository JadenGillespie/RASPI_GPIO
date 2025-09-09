#include <gpiod.h> 
#include <stdlib.h>
#include <iostream> 


class GPIO { 

    public: //for input GPIO(1, line_num); for output GPIO(0,line_num)
        GPIO(int io, int ln_nm) : in_out_bool(io), line_num(ln_nm) {

        chip = gpiod_chip_open_by_name(chipname) ; //open GPIO chip   
            if (chip == NULL) {std::cout<<"Failed to open gpio chip " << chipname <<"\n" ; exit(1) ;} 

        line1 = gpiod_chip_get_line(chip, line_num) ; //open GPIO lines
            if (line1 == NULL) {std::cout<<"Failed to get line " << line_num << "\n" ; exit(1) ;}

        if (!in_out_bool) { //open lines for output
            if(gpiod_line_request_output(line1, "example1", 0)) { 
                std::cout << "Failed to requst gpio output for line " <<line_num << "\n" ; exit(1) ; } 
            //0 if succesful, 1 if not 
        } 

        else if (in_out_bool) { //open lines for input
            if(gpiod_line_request_input(line1, "example1")) {  
                std::cout<< "Failed to request input for line " << line_num << "\n" ; exit(1) ; } 
        }
    }
        ~GPIO() {gpiod_line_release(line1) ; gpiod_chip_close(chip) ;} 

        int output_high (void) { 
            if(gpiod_line_set_value(line1, 1)) {std::cout<<"Failed to set high drive on GPIO line "<<line_num<<"\n" ; exit(1) ;}
            return 0; //0 for success
        }

        int output_low (void) { 
            if(gpiod_line_set_value(line1, 0)) {std::cout<<"Failed to set low drive on GPIO line "<<line_num<<"\n" ; exit(1) ;} 
            return 0; //0 for success 
        }

        int input_read(void) { 
            int val = gpiod_line_get_value(line1) ;//0 for low, 1 for high, -1 for error 
            if (val == -1) {std::cout<<"Failed to retrive input value on line "<<line_num<<"\n" ; exit(1) ;}
            return val ; 

        }

    private: 
        const char* chipname = "gpiochip0" ; 
        struct gpiod_chip* chip = NULL; 
        struct gpiod_line* line1 = NULL; 
        int in_out_bool ;
        int line_num ;

} ; 


