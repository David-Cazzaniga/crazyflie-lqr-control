#include "your_code.h"

#define RAD2DEG(x) ((x) * 180.0 / M_PI)
#define DEG2RAD(x) ((x) * M_PI / 180.0)

/***
 *
 * This file is where you should add you tasks. You already know the structure
 * Required to do so from the work with the simulator.
 *
 * The function yourCodeInit() is set to automatically execute when the
 * quadrotor is started. This is where you need to create your tasks. The
 * scheduler that runs the tasks is already up and running so you should
 * NOT make a call to vTaskStartScheduler();.
 *
 * Below that you can find a few examples of useful function calls and code snippets.
 *
 * For further reference on how this is done: Look into the file stabilizer.c
 * which usually handles the control of the crazyflie.
 *
 ***/

// NO NEED TO CHANGE THIS
static bool emergencyStop = false;
static int emergencyStopTimeout = EMERGENCY_STOP_TIMEOUT_DISABLED;
static StateEstimatorType estimatorType;
// END NO NEED TO CHANGE THIS

// Tasks
STATIC_MEM_TASK_ALLOC(controllerTask, configMINIMAL_STACK_SIZE);
static void controllerTask(void* param);
STATIC_MEM_TASK_ALLOC(filterTask, configMINIMAL_STACK_SIZE);
static void filterTask(void* param);

static sensorData_t sensorData;
static setpoint_t setpoint;
static state_t state;

// Semaphores
static SemaphoreHandle_t sensors_sem;
static SemaphoreHandle_t estimate_sem;

float logEstimate[3];
uint16_t logMotors[4];
float logErrors[5];

void yourCodeInit(void) {
    estimatorType = getStateEstimator();

    // Initialize semaphores
    sensors_sem = xSemaphoreCreateBinary();
    xSemaphoreGive(sensors_sem);
    estimate_sem = xSemaphoreCreateBinary();
    xSemaphoreGive(estimate_sem);

    /*
     * CREATE AND EXECUTE YOUR TASKS FROM HERE
     */
    STATIC_MEM_TASK_CREATE(controllerTask, controllerTask,
                           "CONTROLLER_TASK", NULL, 1);
    STATIC_MEM_TASK_CREATE(filterTask, filterTask,
                           "FILTER_TASK", NULL, 2);
}

/*
 * ADD TASKS HERE
 */
static void controllerTask(void* param) {
    uint32_t tick;
    uint32_t lastWakeTime;

    // Controller parameters
    // Q = diag([5000, 5000, 100, 100, 1]) reaches steady state quickly but oscillates
    // static double K[4][5] = {{-0.07626839552012464052, -0.11306193362197626551, -0.01139194779618401578, -0.01688767097398908776, -0.07402610251968173849},
    //                          {-0.07626839552012464052, 0.11306193362197626551, -0.01139194779618401578, 0.01688767097398908776, 0.07402610251968173849},
    //                          {0.07626839552012464052, 0.11306193362197626551, 0.01139194779618401578, 0.01688767097398908776, -0.07402610251968173849},
    //                          {0.07626839552012464052, -0.11306193362197626551, 0.01139194779618401578, -0.01688767097398908776, 0.07402610251968173849}};

    // // Q = diag([50, 50, 8000, 8000, 1]) wobbly
    // static double K[4][5] = {{-0.00088280988871027868, -0.00130869716700868092, -0.01117370834330408229, -0.01656415610712183226, -0.07402612994599530594},
    //                          {-0.00088280988871027868, 0.00130869716700868092, -0.01117370834330408229, 0.01656415610712183226, 0.07402612994599530594},
    //                          {0.00088280988871027868, 0.00130869716700868092, 0.01117370834330408229, 0.01656415610712183226, -0.07402612994599530594},
    //                          {0.00088280988871027868, -0.00130869716700868092, 0.01117370834330408229, -0.01656415610712183226, 0.07402612994599530594}};

    // // Q = diag([1, 1, 100, 100, 0.01]) wobbly
    // static double K[4][5] = {{-0.00111655514860580169, -0.00165520576574326272, -0.01117435833944219539, -0.01656511196595487553, -0.07400417571001174921},
    //                          {-0.00111655514860580169, 0.00165520576574326272, -0.01117435833944219539, 0.01656511196595487553, 0.07400417571001174921},
    //                          {0.00111655514860580169, 0.00165520576574326272, 0.01117435833944219539, 0.01656511196595487553, -0.07400417571001174921},
    //                          {0.00111655514860580169, -0.00165520576574326272, 0.01117435833944219539, -0.01656511196595487553, 0.07400417571001174921}};

    // // Original K matrix Q = diag([2, 2, 10, 10, 1]) same as simulink
    // static double K[4][5] = {{-0.00498472697775467505, -0.00738946142898620848, -0.01118552026838872879, -0.01658164452993930379, -0.07400417178949100783},
    //                          {-0.00498472697775467505, 0.00738946142898620848, -0.01118552026838872879, 0.01658164452993930379, 0.07400417178949100783},
    //                          {0.00498472697775467505, 0.00738946142898620848, 0.01118552026838872879, 0.01658164452993930379, -0.07400417178949100783},
    //                          {0.00498472697775467505, -0.00738946142898620848, 0.01118552026838872879, -0.01658164452993930379, 0.07400417178949100783}};

    // Q = diag([1, 1, 10, 10, 1]) slower
    static double K[4][5] = {{-0.00352704372079463068, -0.00522856573335674871, -0.01118131777640737901, -0.01657542680063582921, -0.07402410519899618735},
                             {-0.00352704372079463068, 0.00522856573335674871, -0.01118131777640737901, 0.01657542680063582921, 0.07402410519899618735},
                             {0.00352704372079463068, 0.00522856573335674871, 0.01118131777640737901, 0.01657542680063582921, -0.07402410519899618735},
                             {0.00352704372079463068, -0.00522856573335674871, 0.01118131777640737901, -0.01657542680063582921, 0.07402410519899618735}};

    // // Q = diag([1, 1, 100, 100, 1]) more damped
    // static double K[4][5] = {{-0.00111655510536567493, -0.00165520537653182209, -0.01117435798854805526, -0.01656510934087537107, -0.07400195857581519376},
    //                          {-0.00111655510536567493, 0.00165520537653182209, -0.01117435798854805526, 0.01656510934087537107, 0.07400195857581519376},
    //                          {0.00111655510536567493, 0.00165520537653182209, 0.01117435798854805526, 0.01656510934087537107, -0.07400195857581519376},
    //                          {0.00111655510536567493, -0.00165520537653182209, 0.01117435798854805526, -0.01656510934087537107, 0.07400195857581519376}};

    // Q = diag([100, 100, 8000, 8000, 10])
    // static double K[4][5] = {{-0.00124827662031995685, -0.00185046646553157818, -0.01117473632716663688, -0.01656567536465317070, -0.07402610472203809133},
    //                          {-0.00124827662031995685, 0.00185046646553157818, -0.01117473632716663688, 0.01656567536465317070, 0.07402610472203809133},
    //                          {0.00124827662031995685, 0.00185046646553157818, 0.01117473632716663688, 0.01656567536465317070, -0.07402610472203809133},
    //                          {0.00124827662031995685, -0.00185046646553157818, 0.01117473632716663688, -0.01656567536465317070, 0.07402610472203809133}};

    static double pwmConstant = 0.06 * 9.81 / 65536.0 / 4.0;
    static double baseThrust = 10000;

    // Wait for sensors to be calibrated
    lastWakeTime = xTaskGetTickCount();
    while (!sensorsAreCalibrated()) {
        vTaskDelayUntil(&lastWakeTime, F2T(RATE_100_HZ));
    }
    // Initialize tick to something else then 0
    tick = 1;

    double est_rpy[3];
    double gyro_data[3];
    double ref_rpdy[3];
    double errors[5];
    uint16_t motors[4];
    int i;

    LOG_GROUP_START(motorsOutput)
    LOG_ADD(LOG_UINT16, m1, &logMotors[0])
    LOG_ADD(LOG_UINT16, m2, &logMotors[1])
    LOG_ADD(LOG_UINT16, m3, &logMotors[2])
    LOG_ADD(LOG_UINT16, m4, &logMotors[3])
    LOG_GROUP_STOP(ctrlOutput)
    LOG_GROUP_START(ctrlErrors)
    LOG_ADD(LOG_FLOAT, roll_err, &logErrors[0])
    LOG_ADD(LOG_FLOAT, pitch_err, &logErrors[1])
    LOG_ADD(LOG_FLOAT, roll_rate_err, &logErrors[2])
    LOG_ADD(LOG_FLOAT, pitch_rate_err, &logErrors[3])
    LOG_ADD(LOG_FLOAT, yaw_rate_err, &logErrors[4])
    LOG_GROUP_STOP(ctrlErrors)

    while (1) {
        xSemaphoreTake(estimate_sem, portMAX_DELAY);
        stateEstimator(&state, tick);
        est_rpy[0] = (double)state.attitude.roll;
        est_rpy[1] = (double)state.attitude.pitch;
        est_rpy[2] = (double)state.attitude.yaw;
        xSemaphoreGive(estimate_sem);

        xSemaphoreTake(sensors_sem, portMAX_DELAY);
        sensorsAcquire(&sensorData, tick);
        gyro_data[0] = (double)sensorData.gyro.x;
        gyro_data[1] = (double)sensorData.gyro.y;
        gyro_data[2] = (double)sensorData.gyro.z;
        xSemaphoreGive(sensors_sem);

        // Get setpoint
        commanderGetSetpoint(&setpoint, &state);
        ref_rpdy[0] = (double)setpoint.attitude.roll;
        ref_rpdy[1] = (double)setpoint.attitude.pitch;
        ref_rpdy[2] = (double)setpoint.attitudeRate.yaw;

        // Calculate errors
        errors[0] = DEG2RAD(ref_rpdy[0] - est_rpy[0]);    // roll
        errors[1] = DEG2RAD(ref_rpdy[1] - est_rpy[1]);    // pitch
        errors[2] = DEG2RAD(-gyro_data[0]);               // roll rate
        errors[3] = DEG2RAD(-gyro_data[1]);               // pitch rate
        errors[4] = DEG2RAD(ref_rpdy[2] - gyro_data[2]);  // yaw rate

        // Errors in degrees
        // errors[0] = ref_rpdy[0] - est_rpy[0];    // roll
        // errors[1] = ref_rpdy[1] - est_rpy[1];    // pitch
        // errors[2] = -gyro_data[0];               // roll rate
        // errors[3] = -gyro_data[1];               // pitch rate
        // errors[4] = ref_rpdy[2] - gyro_data[2];  // yaw rate

        logErrors[0] = errors[0];
        logErrors[1] = errors[1];
        logErrors[2] = errors[2];
        logErrors[3] = errors[3];
        logErrors[4] = errors[4];

        // LQR

        for (i = 0; i < 4; i++) {
            motors[i] = (uint16_t)((K[i][0] * errors[0] + K[i][1] * errors[1] +
                                    K[i][2] * errors[2] + K[i][3] * errors[3] +
                                    K[i][4] * errors[4]) /
                                       pwmConstant +
                                   baseThrust);
            motors[i] = fmax(0, fmin(motors[i], 65535));
            logMotors[i] = motors[i] - baseThrust;
        }

        // Send motor values to motors
        motorsSetRatio(MOTOR_M1, motors[0]);
        motorsSetRatio(MOTOR_M2, motors[1]);
        motorsSetRatio(MOTOR_M3, motors[2]);
        motorsSetRatio(MOTOR_M4, motors[3]);

        vTaskDelayUntil(&lastWakeTime, F2T(RATE_100_HZ));
        tick++;
    }
}

static void filterTask(void* param) {
    uint32_t tick;
    uint32_t lastWakeTime;

    // Filter parameters
    static double filterGamma = 0.85;
    static double filterTs = 0.005;

    // Wait for sensors to be calibrated
    lastWakeTime = xTaskGetTickCount();
    while (!sensorsAreCalibrated()) {
        vTaskDelayUntil(&lastWakeTime, F2T(1 / filterTs));
    }
    // Initialize tick to something else then 0
    tick = 1;

    double localEstimate[3] = {0.0};
    double th_a[3] = {0.0};
    double th_g[3] = {0.0};

    LOG_GROUP_START(filter)
    LOG_ADD(LOG_FLOAT, r_est, &logEstimate[0])
    LOG_ADD(LOG_FLOAT, p_est, &logEstimate[1])
    LOG_ADD(LOG_FLOAT, y_est, &logEstimate[2])
    LOG_GROUP_STOP(filter)

    while (1) {
        xSemaphoreTake(sensors_sem, portMAX_DELAY);
        sensorsAcquire(&sensorData, tick);
        xSemaphoreGive(sensors_sem);

        // Estimate from accelerometer
        th_a[0] = RAD2DEG(atan2(sensorData.acc.y, sensorData.acc.z));
        th_a[1] = RAD2DEG(atan2(-sensorData.acc.x, sqrt(sensorData.acc.y * sensorData.acc.y + sensorData.acc.z * sensorData.acc.z)));
        th_a[2] = 0.0;

        // Estimate from gyroscope
        th_g[0] = localEstimate[0] + (double)sensorData.gyro.x * filterTs;
        th_g[1] = localEstimate[1] + (double)sensorData.gyro.y * filterTs;
        th_g[2] = localEstimate[2] + (double)sensorData.gyro.z * filterTs;

        // Filter
        localEstimate[0] = (1 - filterGamma) * th_a[0] + filterGamma * th_g[0];
        localEstimate[1] = (1 - filterGamma) * th_a[1] + filterGamma * th_g[1];
        localEstimate[2] = (1 - filterGamma) * th_a[2] + filterGamma * th_g[2];

        logEstimate[0] = localEstimate[0];
        logEstimate[1] = localEstimate[1];
        logEstimate[2] = localEstimate[2];

        // Save estimate state
        xSemaphoreTake(estimate_sem, portMAX_DELAY);
        state.attitude.roll = localEstimate[0];
        state.attitude.pitch = localEstimate[1];
        state.attitude.yaw = localEstimate[2];
        xSemaphoreGive(estimate_sem);

        vTaskDelayUntil(&lastWakeTime, F2T(1 / filterTs));
        tick++;
    }
}

void stabilizerSetEmergencyStop() {
    emergencyStop = true;
}

void stabilizerResetEmergencyStop() {
    emergencyStop = false;
}

void stabilizerSetEmergencyStopTimeout(int timeout) {
    emergencyStop = false;
    emergencyStopTimeout = timeout;
}

/*************************************************
 * CREATE A TASK (Example, a task with priority 5)
 ************************************************/
// STATIC_MEM_TASK_ALLOC(yourTaskName, configMINIMAL_STACK_SIZE);
// STATIC_MEM_TASK_CREATE(yourTaskName, yourTaskName,
//    "TASK_IDENTIFIER_NAME", NULL, 5);

/*************************************************
 * WAIT FOR SENSORS TO BE CALIBRATED
 ************************************************/
// lastWakeTime = xTaskGetTickCount ();
// while(!sensorsAreCalibrated()) {
//     vTaskDelayUntil(&lastWakeTime, F2T(RATE_MAIN_LOOP));
// }

/*************************************************
 * RETRIEVE THE MOST RECENT SENSOR DATA
 *
 * The code creates a variable called sensorData and then calls a function
 * that fills this variable with the latest data from the sensors.
 *
 * sensorData_t sensorData = struct {
 *     Axis3f acc;
 *     Axis3f gyro;
 *     Axis3f mag;
 *     baro_t baro;
 *     zDistance_t zrange;
 *     point_t position;
 * }
 *
 * Before starting the loop, initialize tick:
 * uint32_t tick;
 * tick = 1;
 ************************************************/
// sensorData_t sensorData;
// sensorsAcquire(&sensorData, tick);

/*************************************************
 * RETRIEVE THE SET POINT FROM ANY EXTERNAL COMMAND INTERFACE
 *
 * The code creates a variable called setpoint and then calls a function
 * that fills this variable with the latest command input.
 *
 * setpoint_t setpoint = struct {
 *     uint32_t timestamp;
 *
 *     attitude_t attitude;      // deg
 *     attitude_t attitudeRate;  // deg/s
 *     quaternion_t attitudeQuaternion;
 *     float thrust;
 *     point_t position;         // m
 *     velocity_t velocity;      // m/s
 *     acc_t acceleration;       // m/s^2
 *     bool velocity_body;       // true if velocity is given in body frame; false if velocity is given in world frame
 *
 *     struct {
 *         stab_mode_t x;
 *         stab_mode_t y;
 *         stab_mode_t z;
 *         stab_mode_t roll;
 *         stab_mode_t pitch;
 *         stab_mode_t yaw;
 *         stab_mode_t quat;
 *     } mode;
 * }
 *
 ************************************************/
// state_t state;
// setpoint_t setpoint;
// stateEstimator(&state, tick);
// commanderGetSetpoint(&setpoint, &state);

/*************************************************
 * SENDING OUTPUT TO THE MOTORS
 *
 * The code sends an output to each motor. The output should have the be
 * of the typ unsigned 16-bit integer, i.e. use variables such as:
 * uint16_t value_i
 *
 ************************************************/
// motorsSetRatio(MOTOR_M1, value_1);
// motorsSetRatio(MOTOR_M2, value_2);
// motorsSetRatio(MOTOR_M3, value_3);
// motorsSetRatio(MOTOR_M4, value_4);

/*************************************************
 * LOGGING VALUES THAT CAN BE PLOTTEN IN PYTHON CLIENT
 *
 * We have already set up three log blocks to for the accelerometer data, the
 * gyro data and the setpoints, just uncomment the block to start logging. Use
 * them as reference if you want to add custom blocks.
 *
 ************************************************/

/*
LOG_GROUP_START(acc)
LOG_ADD(LOG_FLOAT, x, &sensorData.acc.x)
LOG_ADD(LOG_FLOAT, y, &sensorData.acc.y)
LOG_ADD(LOG_FLOAT, z, &sensorData.acc.z)
LOG_GROUP_STOP(acc)
*/

/*
LOG_GROUP_START(gyro)
LOG_ADD(LOG_FLOAT, x, &sensorData.gyro.x)
LOG_ADD(LOG_FLOAT, y, &sensorData.gyro.y)
LOG_ADD(LOG_FLOAT, z, &sensorData.gyro.z)
LOG_GROUP_STOP(gyro)
*/

/*
LOG_GROUP_START(ctrltarget)
LOG_ADD(LOG_FLOAT, roll, &setpoint.attitude.roll)
LOG_ADD(LOG_FLOAT, pitch, &setpoint.attitude.pitch)
LOG_ADD(LOG_FLOAT, yaw, &setpoint.attitudeRate.yaw)
LOG_GROUP_STOP(ctrltarget)
*/
