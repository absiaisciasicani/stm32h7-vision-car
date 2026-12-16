//本文件留作接口文件，剩下的元素识别相关的需要自己移植
#include "Element_recognition.h"
#include <stdlib.h> // for abs()


#define TURN_CHECK_NEAR_ROW 100     //near 
#define TURN_CHECK_FAR_ROW  40      // far
#define TURN_CENTER_SHIFT_THRESHOLD 25 // limit value

#define CROSSROAD_NEAR_ROW 90      // 
#define CROSSROAD_FAR_ROW  80      // 
#define CROSSROAD_WIDTH_INCREASE_THRESHOLD 60 // interupt_increase
#define CROSSROAD_MIN_WIDTH 160    //limit value 

#define ROUNDABOUT_OBSTACLE_ROWS_THRESHOLD 20 // 
#define ROUNDABOUT_OBSTACLE_RATIO_THRESHOLD 30 // 
//小车状态变量
struct watch_o watch;

CarStatus car_status;

static void check_turn(struct lineinfo_s *line_data)
{
    // 
    if (line_data[TURN_CHECK_NEAR_ROW].whole_lost || line_data[TURN_CHECK_FAR_ROW].whole_lost) {
        return;
    }

    int center_near = (line_data[TURN_CHECK_NEAR_ROW].left + line_data[TURN_CHECK_NEAR_ROW].right) / 2;
    int center_far = (line_data[TURN_CHECK_FAR_ROW].left + line_data[TURN_CHECK_FAR_ROW].right) / 2;
    int shift = center_far - center_near;

    if (shift < -TURN_CENTER_SHIFT_THRESHOLD) {
        car_status.current_element = LEFT_TURN;
    } else if (shift > TURN_CENTER_SHIFT_THRESHOLD) {
        car_status.current_element = RIGHT_TURN;
    }
}

static void check_crossroad(struct lineinfo_s *line_data)
{
    // 
    for (int y = CROSSROAD_NEAR_ROW; y > CROSSROAD_FAR_ROW; y--) {
        // 
        if (line_data[y].whole_lost || line_data[y-1].whole_lost) continue;

        int width_current = line_data[y].right - line_data[y].left;
        int width_next = line_data[y-1].right - line_data[y-1].left;

        // 
        if ( (width_next - width_current > CROSSROAD_WIDTH_INCREASE_THRESHOLD) &&
             (width_next > CROSSROAD_MIN_WIDTH) &&
             (line_data[y-1].left_lost == 0 && line_data[y-1].right_lost == 0) )
        {
            car_status.current_element = CROSSROAD;
            car_status.element_start_line = y;
            return; // 
        }
    }
}

static void check_roundabout(struct lineinfo_s *line_data)
{
    int obstacle_row_count = 0;
    // 
    for (int y = forward_far; y < 100; y++) {
        if (line_data[y].central_obstacle_flag == 1 && line_data[y].black_pixel_ratio > ROUNDABOUT_OBSTACLE_RATIO_THRESHOLD) {
            obstacle_row_count++;
        } else {
            obstacle_row_count = 0; // 
        }

        if (obstacle_row_count > ROUNDABOUT_OBSTACLE_ROWS_THRESHOLD) {
            car_status.current_element = ROUNDABOUT;
            car_status.element_start_line = y;
            return; // 
        }
    }
}

void recognize_elements(struct lineinfo_s *line_data)
{
    // 
    car_status.current_element = STRAIGHT;

    // 1.
    check_crossroad(line_data);
    if (car_status.current_element == CROSSROAD) {
        return; // ???????,?????????
    }

    // 2. 
    check_roundabout(line_data);
    if (car_status.current_element == ROUNDABOUT) {
        return;
    }
    
    // 3. 
    check_turn(line_data);
}



