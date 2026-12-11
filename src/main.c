#pragma config(Sensor, S1,     sensLeft,       sensorSONAR)
#pragma config(Sensor, S2,     sensCenter,     sensorSONAR)
#pragma config(Sensor, S3,     sensRight,      sensorSONAR)
#pragma config(Motor,  motorA, motLeft,        tmotorNXT, PIDControl, encoder)
#pragma config(Motor,  motorB, motCenter,      tmotorNXT, PIDControl, encoder)
#pragma config(Motor,  motorC, motRight,       tmotorNXT, PIDControl, encoder)

const int DIST_THRESHOLD = 40;
const int PWR_MAX        = -100;
const int PWR_TURN       = -75;
const int PWR_MED        = -50;
const int PWR_SEARCH     = -40;

void driveStraight(int power)
{
    nSyncedMotors = synchAC;
    nSyncedTurnRatio = 100;

    motor[motLeft]   = power;
    motor[motCenter] = power;
}

void tankTurn(int leftPower, int rightPower)
{
    nSyncedMotors = synchNone;

    motor[motCenter] = 0;
    motor[motLeft]   = leftPower;
    motor[motRight]  = rightPower;
}

void medTurn(int leftPower, int rightPower, int centerPower)
{
    nSyncedMotors = synchNone;

    motor[motCenter] = centerPower;
    motor[motLeft]   = leftPower;
    motor[motRight]  = rightPower;
}

void executeOle()
{
    // Gira a esquerda
    tankTurn(-PWR_TURN, PWR_TURN);
    wait1Msec(300);

    // Avanca 100 mm putasso
    driveStraight(PWR_TURN);
    wait1Msec(500);

    // Gira a direita
    tankTurn(PWR_TURN, -PWR_TURN);
    wait1Msec(1200);
}

task main()
{
    bFloatDuringInactiveMotorPWM = true;

    wait1Msec(5000);

    executeOle();

    while (true)
    {
        if (SensorValue[sensCenter] < DIST_THRESHOLD)
        {
            driveStraight(PWR_MAX);
        }
        else if (SensorValue[sensLeft] < DIST_THRESHOLD && SensorValue[sensCenter] < DIST_THRESHOLD)
        {
            medTurn(PWR_TURN, -PWR_TURN, PWR_MED);
        }
        else if (SensorValue[sensRight] < DIST_THRESHOLD && SensorValue[sensCenter] < DIST_THRESHOLD)
        {
            medTurn(-PWR_TURN, PWR_TURN, PWR_MED);
        }
        else if (SensorValue[sensLeft] < DIST_THRESHOLD)
        {
            tankTurn(PWR_MAX, -PWR_MAX);
        }
        else if (SensorValue[sensRight] < DIST_THRESHOLD)
        {
            tankTurn(-PWR_MAX, PWR_MAX);
        }
        else
        {
            tankTurn(PWR_SEARCH, -PWR_SEARCH);
        }

        wait1Msec(50);
    }
}
