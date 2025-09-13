
/**
 * @file       bsp_hr_spo2.c
 * @copyright  Copyright (C) 2025
 * @license    Fiot License
 * @version    1.0.0
 * @date       2025-08-25
 * @author     Han
 * @author     Hai Tran
 *
 * @brief      BSP layer for MAX30102 sensor, supporting heart rate and SpO2
 * calculation
 * @details    Implements bandpass filtering (LPF + HPF) and TERMA-like peak
 * detection. Provides functions for initialization, finger detection, and heart
 * rate/SpO2 computation.
 */

/* Includes ------------------------------------------------------------------*/
#include "bsp_hr_spo2.h"
#include <math.h>
#include <string.h>

/* Private defines -----------------------------------------------------------*/
#define SAMPLE_RATE_HZ (100.0f) /**< Sample rate (Hz) */
#define WINDOW_SIZE (350) /**< Buffer size (5 seconds at 100Hz) */

#define PROC_LEN (350)                 /**< Processing window length */
#define LPF_N (5)                      /**< Low-pass filter order */
#define HPF_N (3)                      /**< High-pass filter order */
#define W_EVT (10)                     /**< TERMA event window (samples) */
#define W_CYCLE (70)                   /**< TERMA cycle window (samples) */
#define SPO2_MIN_CLAMP (70.0f)         /**< SpO2 lower bound (%) */
#define SPO2_MAX_CLAMP (99.0f)         /**< SpO2 upper bound (%) */
#define FINGER_IR_DC_THRESHOLD (190000u) /**< DC threshold for finger detection */
#define FINGER_IR_DC_THRESHOLD_MEASURE (50000)
#define MAX_RR (10)
#define MAX_PEAKS (20)
#define MEASURE_VER_4_0_0
/* Private variables ---------------------------------------------------------*/
static uint32_t ir_buf[WINDOW_SIZE];  /**< Circular buffer for IR samples */
static uint32_t red_buf[WINDOW_SIZE]; /**< Circular buffer for Red samples */
static int buf_index = 0;             /**< Current buffer index */
static int buf_full = 0;              /**< Buffer full flag */
uint32_t sample_count = 0;          /**< Current sample count in buffer */
static uint32_t npeak = 0;
static float hr_bpm = 0;
static double enh[PROC_LEN];

extern I2C_HandleTypeDef hi2c1; /**< I2C handle from user project */

#ifndef MEASURE_VER_4_0_0
static uint32_t ir_buffer[PROC_LEN];
static uint32_t red_buffer[PROC_LEN];
static double ir_mean = 0, red_mean = 0;
static double duration_sec = 0;
static double ratio = 0;
static float spo2 = 0;
static float threshold = 0;
#endif

common_patient_data_t b_data_buffer;
/* Private function prototypes -----------------------------------------------*/
/**
 * @brief      Push a new sample into circular buffers
 * @param ir   Infrared sample value
 * @param red  Red sample value
 */
static void push_sample(uint32_t ir, uint32_t red);

/**
 * @brief      Get current number of samples in buffer
 * @return     Number of valid samples
 */
static int current_length(void);

/**
 * @brief      Copy the last PROC_LEN samples from circular buffers
 * @param dst_ir  Destination buffer for IR samples
 * @param dst_red Destination buffer for Red samples
 */
static void copy_tail(uint32_t *dst_ir, uint32_t *dst_red);

/**
 * @brief      Apply bandpass filter (LPF + HPF) to input signal
 * @param in_u32 Input signal (uint32_t)
 * @param out    Output filtered signal (double)
 * @param n      Number of samples
 */
static void bandpass_process(const uint32_t *in_u32, double *out, int n);

/**
 * @brief      Detrend (mean removal) and square the signal
 * @param in   Input signal
 * @param out  Output squared signal
 * @param n    Number of samples
 */
static void detrend_and_square(const double *in, double *out, int n);

/**
 * @brief      Compute moving average over a window
 * @param in   Input signal
 * @param out  Output smoothed signal
 * @param n    Number of samples
 * @param w    Window size
 */
static void moving_average(const double *in, double *out, int n, int w);

/**
 * @brief      Detect peaks using TERMA-like algorithm
 * @param enh       Enhanced (squared) signal
 * @param n         Number of samples
 * @param peak_idx  Array to store peak indices
 * @param max_peaks Maximum number of peaks to detect
 * @return          Number of detected peaks
 */
static uint32_t peak_detect_terma(const double *enh,
                                  int n,
                                  uint32_t *peak_idx,
                                  uint32_t max_peaks);

/**
 * @brief      Estimate heart rate from peak indices
 * @param peak_idx Array of peak indices
 * @param peak_cnt Number of detected peaks
 * @return         Heart rate in BPM
 */
static uint32_t estimate_hr_bpm(const uint32_t *peak_idx, uint32_t peak_cnt);

/**
 * @brief      Compute SpO2 from AC/DC ratio
 * @param ir_bp     Bandpassed IR signal
 * @param red_bp    Bandpassed Red signal
 * @param n         Number of samples
 * @param ir_dc_u32  Raw IR signal
 * @param red_dc_u32 Raw Red signal
 * @return          SpO2 percentage
 */
static float compute_spo2_from_ratio(const double *ir_bp,
                                     const double *red_bp,
                                     int n,
                                     const uint32_t *ir_dc_u32,
                                     const uint32_t *red_dc_u32);

#ifdef MEASURE_VER_4_0_0
/**
 * @brief Detect peaks using TERMA-like algorithm with adaptive threshold
 * @param enh       Enhanced (squared) signal
 * @param n         Number of samples
 * @param peak_idx  Array to store peak indices
 * @param max_peaks Maximum number of peaks to detect
 * @param threshold Minimum amplitude for peak detection
 * @return Number of detected peaks
 */
static unsigned peak_detect_terma_with_threshold(const double *enh, int n,
                                                 uint32_t *peak_idx,
                                                 uint32_t max_peaks,
                                                 float threshold);
#endif
/* Public instance -----------------------------------------------------------*/
bsp_hr_spo2_t hr_spo2_sen_1 =
{
    .hi2c = &hi2c1,
    .active = BSP_HR_SPO2_DEACTIVE,
    .data = {0}
};

///* Public functions ----------------------------------------------------------*/
bsp_hr_spo2_operation_status_t bsp_hr_spo2_init(bsp_hr_spo2_t *dev) 
{
  if (!dev || !dev->hi2c)
    return BSP_HR_SPO2_OPERATION_FAILED;

  if (drv_max30102_init(dev->hi2c) == DRV_MAX30102_OK) {
    memset(ir_buf, 0, sizeof(ir_buf));
    memset(red_buf, 0, sizeof(red_buf));
    buf_index = 0;
    buf_full = 0;
    sample_count = 0;
    dev->active = BSP_HR_SPO2_ACTIVE;
    dev->data.hr_val = 0;
    dev->data.spo2_val = 0;
    return BSP_HR_SPO2_OPERATION_SUCCESS;

  }
  dev->active = BSP_HR_SPO2_DEACTIVE;
  return BSP_HR_SPO2_OPERATION_FAILED;
}

#ifdef  MEASURE_VER_1_0_0
bsp_hr_spo2_measure_state_t bsp_hr_spo2_measure(bsp_hr_spo2_t *dev)
{
   if (!dev || dev->active != BSP_HR_SPO2_ACTIVE)
   {
       return BSP_HR_SPO2_MEASURE_PENDING;
   }

   drv_max30102_sample_t sample;
   if (drv_max30102_read_sample(dev->hi2c, &sample) != DRV_MAX30102_OK)
   {
       return BSP_HR_SPO2_MEASURE_PENDING;
   }

   // Không có ngón tay
   if (sample.ir < FINGER_IR_DC_THRESHOLD)
   {
       sample_count = 0; // reset nếu mất tín hiệu
       return BSP_HR_SPO2_MEASURE_PENDING;
   }

   // --- Lưu mẫu ---
   if (sample_count < PROC_LEN)
   {
       ir_buffer[sample_count]  = sample.ir;
       red_buffer[sample_count] = sample.red;
       sample_count++;
   }

   // --- Đủ dữ liệu để xử lý ---
   if (sample_count >= PROC_LEN)
   {
       // Reset biến
       ir_mean  = 0.0f;
       red_mean = 0.0f;
       npeak    = 0;
       hr_bpm   = 0;
       spo2     = 0;

       // --- Tính DC mean ---
       for (int i = 0; i < PROC_LEN; i++)
       {
           ir_mean  += ir_buffer[i];
           red_mean += red_buffer[i];
       }
       ir_mean  /= PROC_LEN;
       red_mean /= PROC_LEN;

       if (ir_mean < 1.0f || red_mean < 1.0f)
       {
           sample_count = 0;
           return BSP_HR_SPO2_MEASURE_PENDING;
       }

       // --- Peak detection ---
       threshold = ir_mean * 0.002f; // 0.2% DC, nhạy hơn nhiều
       int last_peak = -30;

       for (int i = 1; i < PROC_LEN - 1; i++)
       {
           float v      = ir_buffer[i] - ir_mean;
           float v_prev = ir_buffer[i-1] - ir_mean;
           float v_next = ir_buffer[i+1] - ir_mean;

           if ((v > threshold) &&
               (v > v_prev) &&
               (v > v_next) &&
               (i - last_peak > 25)) // ~0.25s refractory @100Hz
           {
               npeak++;
               last_peak = i;
           }
       }

       // --- HR ---
       duration_sec = (double)PROC_LEN / 100.0; // giả sử 100Hz
       if (npeak > 1)
       {
           hr_bpm = ((float)npeak / duration_sec) * 60.0f;
       }

       if (hr_bpm >= 30.0f && hr_bpm <= 200.0f) // nới rộng để test
       {
           b_data_buffer.hr = hr_bpm;
       }

       // --- SpO2 ---
       float red_ac = 0, ir_ac = 0;
       for (int i = 0; i < PROC_LEN; i++)
       {
           red_ac += fabsf(red_buffer[i] - red_mean);
           ir_ac  += fabsf(ir_buffer[i]  - ir_mean);
       }

       if (ir_ac > 0 && red_ac > 0)
       {
           float R = (red_ac / red_mean) / (ir_ac / ir_mean);
           spo2 = 110.0f - 25.0f * R;

           if (spo2 > 100.0f) spo2 = 100.0f;
           if (spo2 < 70.0f)  spo2 = 70.0f;

           b_data_buffer.spo2 = spo2;
       }

       // Reset buffer
       sample_count = 0;
       return BSP_HR_SPO2_MEASURE_SUCCESS;
   }

   return BSP_HR_SPO2_MEASURE_PENDING;
}

bsp_hr_spo2_measure_state_t bsp_hr_spo2_measure(bsp_hr_spo2_t *dev)
{
   if (!dev || dev->active != BSP_HR_SPO2_ACTIVE)
   {
       return BSP_HR_SPO2_MEASURE_PENDING;
   }

   drv_max30102_sample_t sample;
   if (drv_max30102_read_sample(dev->hi2c, &sample) != DRV_MAX30102_OK)
   {
       return BSP_HR_SPO2_MEASURE_PENDING;
   }

   // Không có ngón tay
   if (sample.ir < FINGER_IR_DC_THRESHOLD)
   {
       sample_count = 0; // reset nếu mất tín hiệu
       return BSP_HR_SPO2_MEASURE_PENDING;
   }

   // --- Lưu mẫu ---
   if (sample_count < PROC_LEN)
   {
       ir_buffer[sample_count]  = sample.ir;
       red_buffer[sample_count] = sample.red;
       sample_count++;
   }

   // --- Đủ dữ liệu để xử lý ---
   if (sample_count >= PROC_LEN)
   {
       // Reset biến
       ir_mean  = 0.0f;
       red_mean = 0.0f;
       npeak    = 0;
       hr_bpm   = 0;
       spo2     = 0;

       // --- Tính DC mean ---
       for (int i = 0; i < PROC_LEN; i++)
       {
           ir_mean  += ir_buffer[i];
           red_mean += red_buffer[i];
       }
       ir_mean  /= PROC_LEN;
       red_mean /= PROC_LEN;

       if (ir_mean < 1.0f || red_mean < 1.0f)
       {
           sample_count = 0;
           return BSP_HR_SPO2_MEASURE_PENDING;
       }

       // --- Peak detection (HR) ---
       threshold = ir_mean * 0.002f; // 0.2% DC
       int last_peak = -30;

       for (int i = 1; i < PROC_LEN - 1; i++)
       {
           float v      = ir_buffer[i] - ir_mean;
           float v_prev = ir_buffer[i-1] - ir_mean;
           float v_next = ir_buffer[i+1] - ir_mean;

           if ((v > threshold) &&
               (v > v_prev) &&
               (v > v_next) &&
               (i - last_peak > 25)) // ~0.25s refractory @100Hz
           {
               npeak++;
               last_peak = i;
           }
       }

       // --- HR ---
       duration_sec = (double)PROC_LEN / 100.0; // giả sử 100Hz
       if (npeak > 1)
       {
           hr_bpm = ((float)npeak / duration_sec) * 60.0f;
       }

       if (hr_bpm >= 40.0f && hr_bpm <= 180.0f)
       {
           b_data_buffer.hr = hr_bpm;
       }

       // --- SpO2 ---
       float red_ac_sq = 0, ir_ac_sq = 0;
       for (int i = 0; i < PROC_LEN; i++)
       {
           float r_diff = red_buffer[i] - red_mean;
           float ir_diff = ir_buffer[i] - ir_mean;
           red_ac_sq += r_diff * r_diff;
           ir_ac_sq  += ir_diff * ir_diff;
       }

       if (ir_ac_sq > 0 && red_ac_sq > 0)
       {
           float red_rms = sqrtf(red_ac_sq / PROC_LEN);
           float ir_rms  = sqrtf(ir_ac_sq  / PROC_LEN);

           float R = (red_rms / red_mean) / (ir_rms / ir_mean);

           spo2 = 110.0f - 25.0f * R;

           // Clamp
           if (spo2 > 100.0f) spo2 = 100.0f;
           if (spo2 < 70.0f)  spo2 = 70.0f;

           // Làm mượt SpO2 bằng EMA (α = 0.2)
           static float spo2_filtered = 95.0f;
           spo2_filtered = spo2_filtered * 0.8f + spo2 * 0.2f;

           b_data_buffer.spo2 = spo2_filtered;
       }

       // Reset buffer để đo tiếp
       sample_count = 0;
       return BSP_HR_SPO2_MEASURE_SUCCESS;
   }

   return BSP_HR_SPO2_MEASURE_PENDING;
}

bsp_hr_spo2_measure_state_t bsp_hr_spo2_measure(bsp_hr_spo2_t *dev)
{
   if (!dev || dev->active != BSP_HR_SPO2_ACTIVE)
   {
     return BSP_HR_SPO2_MEASURE_PENDING;
   }

   drv_max30102_sample_t sample;
   if (drv_max30102_read_sample(dev->hi2c, &sample) != DRV_MAX30102_OK)
   {
     return BSP_HR_SPO2_MEASURE_PENDING;
   }

   // FINGER THRESHOLD
   if (sample.ir < FINGER_IR_DC_THRESHOLD)
   {
       sample_count = 0;
       return BSP_HR_SPO2_MEASURE_PENDING;
   }

   // --- Save sample ---
   if (sample_count < PROC_LEN)
   {
       ir_buffer[sample_count]  = sample.ir;
       red_buffer[sample_count] = sample.red;
       sample_count++;
   }

   // --- If enough data ---
   if (sample_count >= PROC_LEN)
   {
       // Reset mean before processing
       ir_mean  = 0.0f;
       red_mean = 0.0f;

       for (int i = 0; i < PROC_LEN; i++)
       {
           ir_mean  += ir_buffer[i];
           red_mean += red_buffer[i];
       }

       ir_mean  /= PROC_LEN;
       red_mean /= PROC_LEN;

       if (ir_mean < 1.0f || red_mean < 1.0f)
       {
           sample_count = 0;
           return BSP_HR_SPO2_MEASURE_PENDING;
       }

       // --- Peak detection (HR) ---
       threshold = ir_mean * 0.002f; // 0.2% DC
       int last_peak = -30;
       int peak_idx[20]; // max 20 peak
       int peak_cnt = 0;

       for (int i = 1; i < PROC_LEN - 1; i++)
       {
           float v      = ir_buffer[i] - ir_mean;
           float v_prev = ir_buffer[i-1] - ir_mean;
           float v_next = ir_buffer[i+1] - ir_mean;

           if ((v > threshold) &&
               (v > v_prev) &&
               (v > v_next) &&
               (i - last_peak > 25)) // refractory
           {
               if (peak_cnt < 20)
                   peak_idx[peak_cnt++] = i;
               last_peak = i;
           }
       }

       // --- HR from RR interval ---
       if (peak_cnt > 1)
       {
           float rr_sum = 0;
           int rr_n = 0;
           for (int i = 1; i < peak_cnt; i++)
           {
               rr_sum += (peak_idx[i] - peak_idx[i-1]);
               rr_n++;
           }

           if (rr_n > 0)
           {
               float rr_mean = rr_sum / rr_n;  // đơn vị: sample
               float rr_sec  = rr_mean / 100.0f; // giả sử 100Hz
               hr_bpm = 60.0f / rr_sec;

               // Clamp HR
               if (hr_bpm >= 40.0f && hr_bpm <= 180.0f)
               {
                   static float hr_filtered = 75.0f;
                   hr_filtered = hr_filtered * 0.7f + hr_bpm * 0.3f; // EMA
                   b_data_buffer.hr = hr_filtered;
               }
           }
       }

       // --- Spo2 ---
       float red_ac_sq = 0, ir_ac_sq = 0;
       for (int i = 0; i < PROC_LEN; i++)
       {
           float r_diff = red_buffer[i] - red_mean;
           float ir_diff = ir_buffer[i] - ir_mean;
           red_ac_sq += r_diff * r_diff;
           ir_ac_sq  += ir_diff * ir_diff;
       }

       if (ir_ac_sq > 0 && red_ac_sq > 0)
       {
           float red_rms = sqrtf(red_ac_sq / PROC_LEN);
           float ir_rms  = sqrtf(ir_ac_sq  / PROC_LEN);

           float R = (red_rms / red_mean) / (ir_rms / ir_mean);

           spo2 = 110.0f - 25.0f * R;

           if (spo2 > 100.0f) spo2 = 100.0f;
           if (spo2 < 70.0f)  spo2 = 70.0f;

           static float spo2_filtered = 95.0f;
           spo2_filtered = spo2_filtered * 0.8f + spo2 * 0.2f;
           b_data_buffer.spo2 = spo2_filtered;
       }

       sample_count = 0;
       return BSP_HR_SPO2_MEASURE_SUCCESS;
   }

   return BSP_HR_SPO2_MEASURE_PENDING;
}

bsp_hr_spo2_measure_state_t bsp_hr_spo2_measure(bsp_hr_spo2_t *dev)
{
   if (!dev || dev->active != BSP_HR_SPO2_ACTIVE)
       return BSP_HR_SPO2_MEASURE_PENDING;

   drv_max30102_sample_t sample;
   if (drv_max30102_read_sample(dev->hi2c, &sample) != DRV_MAX30102_OK)
       return BSP_HR_SPO2_MEASURE_PENDING;

   // Kiểm tra có ngón tay
   if (sample.ir < FINGER_IR_DC_THRESHOLD)
   {
       sample_count = 0;
       return BSP_HR_SPO2_MEASURE_PENDING;
   }

   // Lưu mẫu
   if (sample_count < PROC_LEN)
   {
       ir_buffer[sample_count]  = sample.ir;
       red_buffer[sample_count] = sample.red;
       sample_count++;
   }

   // Xử lý khi đủ mẫu
   if (sample_count >= PROC_LEN)
   {
       float ir_mean = 0, red_mean = 0;
       for (int i = 0; i < PROC_LEN; i++)
       {
           ir_mean  += ir_buffer[i];
           red_mean += red_buffer[i];
       }
       ir_mean  /= PROC_LEN;
       red_mean /= PROC_LEN;

       if (ir_mean < 1.0f || red_mean < 1.0f)
       {
           sample_count = 0;
           return BSP_HR_SPO2_MEASURE_PENDING;
       }

       // --- Peak detection ---
       float threshold = ir_mean * 0.002f;
       int last_peak = -30;
       int peak_idx[20];
       int peak_cnt = 0;

       for (int i = 1; i < PROC_LEN - 1; i++)
       {
           float v      = ir_buffer[i] - ir_mean;
           float v_prev = ir_buffer[i-1] - ir_mean;
           float v_next = ir_buffer[i+1] - ir_mean;

           if ((v > threshold) &&
               (v > v_prev) &&
               (v > v_next) &&
               (i - last_peak > 25))
           {
               if (peak_cnt < 20)
                   peak_idx[peak_cnt++] = i;
               last_peak = i;
           }
       }

       // --- HR từ RR interval ---
       if (peak_cnt > 1)
       {
           float rr_sum = 0;
           for (int i = 1; i < peak_cnt; i++)
               rr_sum += (peak_idx[i] - peak_idx[i-1]);

           float rr_mean = rr_sum / (peak_cnt - 1);
           float hr_bpm_local = 60.0f / (rr_mean / 100.0f);

           if (hr_bpm_local >= 40.0f && hr_bpm_local <= 180.0f)
           {
               static float hr_filtered = 75.0f;
               hr_filtered = hr_filtered * 0.7f + hr_bpm_local * 0.3f;
               b_data_buffer.hr = hr_filtered;
           }
       }

       // --- SpO2 RMS method ---
       float red_ac_sq = 0, ir_ac_sq = 0;
       for (int i = 0; i < PROC_LEN; i++)
       {
           float r_diff  = red_buffer[i] - red_mean;
           float ir_diff = ir_buffer[i] - ir_mean;
           red_ac_sq += r_diff * r_diff;
           ir_ac_sq  += ir_diff * ir_diff;
       }

       if (red_ac_sq > 0 && ir_ac_sq > 0)
       {
           float R = (sqrtf(red_ac_sq / PROC_LEN) / red_mean) /
                     (sqrtf(ir_ac_sq / PROC_LEN)  / ir_mean);

           float spo2_local = 110.0f - 25.0f * R;
           if (spo2_local > 100.0f) spo2_local = 100.0f;
           if (spo2_local < 70.0f)  spo2_local = 70.0f;

           static float spo2_filtered = 95.0f;
           spo2_filtered = spo2_filtered * 0.8f + spo2_local * 0.2f;
           b_data_buffer.spo2 = spo2_filtered;
       }

       sample_count = 0;
       return BSP_HR_SPO2_MEASURE_SUCCESS;
   }

   return BSP_HR_SPO2_MEASURE_PENDING;
}
#endif

#ifdef MEASURE_VER_2_0_0
bsp_hr_spo2_measure_state_t bsp_hr_spo2_measure(bsp_hr_spo2_t *dev)
{
    if (!dev || dev->active != BSP_HR_SPO2_ACTIVE)
    {
      return BSP_HR_SPO2_MEASURE_PENDING;
    }

    drv_max30102_sample_t sample;
    if (drv_max30102_read_sample(dev->hi2c, &sample) != DRV_MAX30102_OK)
    {
      return BSP_HR_SPO2_MEASURE_PENDING;
    }

    // Detect finger
    if (sample.ir < FINGER_IR_DC_THRESHOLD)
    {
        sample_count = 0;
        return BSP_HR_SPO2_MEASURE_PENDING;
    }

    // Save sample
    if (sample_count < PROC_LEN)
    {
        ir_buffer[sample_count]  = sample.ir;
        red_buffer[sample_count] = sample.red;
        sample_count++;
    }

    // Process when enough data
    if (sample_count >= PROC_LEN)
    {
        float ir_mean = 0, red_mean = 0;
        for (int i = 0; i < PROC_LEN; i++)
        {
            ir_mean  += ir_buffer[i];
            red_mean += red_buffer[i];
        }
        ir_mean  /= PROC_LEN;
        red_mean /= PROC_LEN;

        if (ir_mean < 1.0f || red_mean < 1.0f)
        {
            sample_count = 0;
            return BSP_HR_SPO2_MEASURE_PENDING;
        }

        // --- Peak detection ---
        float threshold = ir_mean * 0.002f;
        static int last_peak_idx = -30;
        int peak_idx[MAX_PEAKS];
        int peak_cnt = 0;

        for (int i = 1; i < PROC_LEN - 1; i++)
        {
            float v      = ir_buffer[i] - ir_mean;
            float v_prev = ir_buffer[i-1] - ir_mean;
            float v_next = ir_buffer[i+1] - ir_mean;

            if ((v > threshold) && (v > v_prev) && (v > v_next) && (i - last_peak_idx > 25))
            {
                if (peak_cnt < MAX_PEAKS)
                    peak_idx[peak_cnt++] = i;
                last_peak_idx = i;
            }
        }

        // --- HR from RR sliding window ---
        static float rr_buffer[MAX_RR] = {0};
        static int rr_index = 0;
        float hr_bpm_local = 0;

        if (peak_cnt > 1)
        {
            for (int i = 1; i < peak_cnt; i++)
            {
                float rr = (peak_idx[i] - peak_idx[i-1]) / 100.0f; // giây
                rr_buffer[rr_index++] = rr;
                if (rr_index >= MAX_RR) rr_index = 0;
            }

            // Avg RR
            float rr_sum = 0;
            int rr_count = 0;
            for (int i = 0; i < MAX_RR; i++)
            {
                if (rr_buffer[i] > 0)
                {
                    rr_sum += rr_buffer[i];
                    rr_count++;
                }
            }

            if (rr_count > 0)
            {
                float rr_mean = rr_sum / rr_count;
                hr_bpm_local = 60.0f / rr_mean;

                if (hr_bpm_local >= 40.0f && hr_bpm_local <= 180.0f)
                {
                    static float hr_filtered = 75.0f;
                    hr_filtered = hr_filtered * 0.7f + hr_bpm_local * 0.3f;
                    b_data_buffer.hr = hr_filtered;
                }
            }
        }

        // --- SpO2 RMS + EMA ---
        float red_ac_sq = 0, ir_ac_sq = 0;
        for (int i = 0; i < PROC_LEN; i++)
        {
            float r_diff  = red_buffer[i] - red_mean;
            float ir_diff = ir_buffer[i] - ir_mean;
            red_ac_sq += r_diff * r_diff;
            ir_ac_sq  += ir_diff * ir_diff;
        }

        if (red_ac_sq > 0 && ir_ac_sq > 0)
        {
            float R = (sqrtf(red_ac_sq / PROC_LEN) / red_mean) /
                      (sqrtf(ir_ac_sq / PROC_LEN)  / ir_mean);

            float spo2_local = 110.0f - 25.0f * R;
            if (spo2_local > 100.0f) spo2_local = 100.0f;
            if (spo2_local < 70.0f)  spo2_local = 70.0f;

            static float spo2_filtered = 95.0f;
            spo2_filtered = spo2_filtered * 0.8f + spo2_local * 0.2f;
            b_data_buffer.spo2 = spo2_filtered;
        }

        sample_count = 0;
        return BSP_HR_SPO2_MEASURE_SUCCESS;
    }

    return BSP_HR_SPO2_MEASURE_PENDING;
}
#endif

#ifdef MEASURE_VER_3_0_0
bsp_hr_spo2_measure_state_t bsp_hr_spo2_measure(bsp_hr_spo2_t *dev)
{
    if (!dev || dev->active != BSP_HR_SPO2_ACTIVE)
    {
      return BSP_HR_SPO2_MEASURE_PENDING;
    }
    
    drv_max30102_sample_t sample;
    if (drv_max30102_read_sample(dev->hi2c, &sample) != DRV_MAX30102_OK)
    {
      return BSP_HR_SPO2_MEASURE_PENDING;
    }
    
    if (sample.ir < FINGER_IR_DC_THRESHOLD_MEASURE)
    {
        sample_count = 0;
        return BSP_HR_SPO2_MEASURE_PENDING;
    }

    // Save sample
    if (sample_count < WINDOW_SIZE)
    {
        ir_buf[sample_count]  = sample.ir;
        red_buf[sample_count] = sample.red;
        sample_count++;
    }

    if (sample_count >= WINDOW_SIZE)
    {
        // --- Copy last PROC_LEN samples ---
        uint32_t ir_u32[PROC_LEN], red_u32[PROC_LEN];
        for (int i = 0; i < PROC_LEN; i++)
        {
            int idx = sample_count - PROC_LEN + i;
            ir_u32[i]  = ir_buf[idx];
            red_u32[i] = red_buf[idx];
        }

        // --- Bandpass filter ---
        double ir_bp[PROC_LEN], red_bp[PROC_LEN];
        bandpass_process(ir_u32, ir_bp, PROC_LEN);
        bandpass_process(red_u32, red_bp, PROC_LEN);

        // --- Detrend & square IR signal for peak detection ---
        detrend_and_square(ir_bp, enh, PROC_LEN);

        //------------------
        float ir_ac_threshold = 0.0f;
        for (int i = 0; i < PROC_LEN; i++)
        {
          ir_ac_threshold += fabs(ir_bp[i] - ir_mean);
        }
            
        ir_ac_threshold /= PROC_LEN;
        ir_ac_threshold *= 0.15f;

        // --- Peak detection (TERMA-like) ---
        uint32_t peak_idx[8];
        npeak = peak_detect_terma(enh, PROC_LEN, peak_idx, 8);

        // --- HR from RR intervals ---
        if (npeak > 1)
        {
            float rr_sum = 0;
            for (uint32_t i = 1; i < npeak; i++)
            {
              rr_sum += (peak_idx[i] - peak_idx[i-1]) / SAMPLE_RATE_HZ;
            }
            
            float rr_mean = rr_sum / (npeak - 1);
            hr_bpm = 60.0f / rr_mean;
            if (hr_bpm >= 40.0f && hr_bpm <= 180.0f)
            {
              static float hr_filtered = 75.0f;
              hr_filtered = hr_filtered * 0.7f + hr_bpm * 0.3f;
              b_data_buffer.hr = hr_filtered;
            }
        }

        // --- SpO2 from AC/DC ratio ---
        double ir_mean = 0, red_mean = 0;
        for (int i = 0; i < PROC_LEN; i++)
        {
            ir_mean  += ir_u32[i];
            red_mean += red_u32[i];
        }
        ir_mean /= PROC_LEN;
        red_mean /= PROC_LEN;

        double ir_ac = 0, red_ac = 0;
        for (int i = 0; i < PROC_LEN; i++)
        {
            ir_ac  += ir_bp[i] * ir_bp[i];
            red_ac += red_bp[i] * red_bp[i];
        }
        ir_ac  = sqrt(ir_ac / PROC_LEN);
        red_ac = sqrt(red_ac / PROC_LEN);

        float R = (float)((red_ac / red_mean) / (ir_ac / ir_mean));
        float spo2 = -45.06f * R * R + 30.354f * R + 104.845f;
        if (spo2 > 100.0f) spo2 = 100.0f;
        if (spo2 < 70.0f)  spo2 = 70.0f;

        static float spo2_filtered = 95.0f;
        spo2_filtered = spo2_filtered * 0.8f + spo2 * 0.2f;
        b_data_buffer.spo2 = spo2_filtered;
        

        sample_count = 0;
        return BSP_HR_SPO2_MEASURE_SUCCESS;
    }

    return BSP_HR_SPO2_MEASURE_PENDING;
}
#endif

#ifdef MEASURE_VER_4_0_0
bsp_hr_spo2_measure_state_t bsp_hr_spo2_measure(bsp_hr_spo2_t *dev)
{
    if (!dev || dev->active != BSP_HR_SPO2_ACTIVE)
    {
      return BSP_HR_SPO2_MEASURE_PENDING;
    }

    drv_max30102_sample_t sample;
    if (drv_max30102_read_sample(dev->hi2c, &sample) != DRV_MAX30102_OK)
    {
      return BSP_HR_SPO2_MEASURE_PENDING;
    }

    if (sample.ir < FINGER_IR_DC_THRESHOLD_MEASURE)
    {
      sample_count = 0;
      return BSP_HR_SPO2_MEASURE_PENDING;
    }

    // Save sample
    if (sample_count < WINDOW_SIZE)
    {
      ir_buf[sample_count]  = sample.ir;
      red_buf[sample_count] = sample.red;
      sample_count++;
    }

    if (sample_count >= WINDOW_SIZE)
    {
      // --- Copy last PROC_LEN samples ---
      uint32_t ir_u32[PROC_LEN], red_u32[PROC_LEN];
      for (int i = 0; i < PROC_LEN; i++)
      {
        int idx = sample_count - PROC_LEN + i;
        ir_u32[i]  = ir_buf[idx];
        red_u32[i] = red_buf[idx];
      }

      // --- Bandpass filter ---
      double ir_bp[PROC_LEN], red_bp[PROC_LEN];
      bandpass_process(ir_u32, ir_bp, PROC_LEN);
      bandpass_process(red_u32, red_bp, PROC_LEN);

      // --- Detrend & square IR signal for peak detection ---
      detrend_and_square(ir_bp, enh, PROC_LEN);

      // --- Compute adaptive threshold ---
      double ir_mean = 0;
      for (int i = 0; i < PROC_LEN; i++)
      {
        ir_mean += ir_bp[i];
      }
      ir_mean /= PROC_LEN;

      float ir_ac_threshold = 0.0f;
      for (int i = 0; i < PROC_LEN; i++)
      {
        ir_ac_threshold += fabs(ir_bp[i] - ir_mean);
      }

      ir_ac_threshold /= PROC_LEN;
      ir_ac_threshold *= 0.15f; // 15% biên độ AC

      // --- Peak detection using adaptive threshold ---
      uint32_t peak_idx[8];
      npeak = peak_detect_terma_with_threshold(enh, PROC_LEN, peak_idx, 8, ir_ac_threshold);

      // --- HR from RR intervals ---
      if (npeak > 1)
      {
        float rr_sum = 0;
        for (uint32_t i = 1; i < npeak; i++)
            rr_sum += (peak_idx[i] - peak_idx[i-1]) / SAMPLE_RATE_HZ;

        float rr_mean = rr_sum / (npeak - 1);
        hr_bpm = 60.0f / rr_mean;
        if (hr_bpm >= 40.0f && hr_bpm <= 180.0f)
        {
            static float hr_filtered = 75.0f;
            hr_filtered = hr_filtered * 0.5f + hr_bpm * 0.5f;
            b_data_buffer.hr = hr_filtered;
        }
      }

      // --- SpO2 from AC/DC ratio ---
      double red_mean = 0;
      for (int i = 0; i < PROC_LEN; i++)
      {
        red_mean += red_u32[i];
      }

      red_mean /= PROC_LEN;

      double ir_ac = 0, red_ac = 0;
      for (int i = 0; i < PROC_LEN; i++)
      {
        ir_ac  += ir_bp[i] * ir_bp[i];
        red_ac += red_bp[i] * red_bp[i];
      }
      ir_ac  = sqrt(ir_ac / PROC_LEN);
      red_ac = sqrt(red_ac / PROC_LEN);

      float R = (float)((red_ac / red_mean) / (ir_ac / ir_mean));
      float spo2 = -45.06f * R * R + 30.354f * R + 104.845f;

      if (spo2 > 100.0f)
      {
        spo2 = 100.0f;
      }
      if (spo2 < 70.0f)
      {
        spo2 = 70.0f;
      }

      static float spo2_filtered = 95.0f;
      spo2_filtered = spo2_filtered * 0.5f + spo2 * 0.5f; // Reduce EMA
      b_data_buffer.spo2 = spo2_filtered;

      // --- Shift buffer instead of reset ---
      for (int i = PROC_LEN; i < sample_count; i++)
      {
          ir_buf[i - PROC_LEN]  = ir_buf[i];
          red_buf[i - PROC_LEN] = red_buf[i];
      }
      sample_count -= PROC_LEN;

      return BSP_HR_SPO2_MEASURE_SUCCESS;
    }

    return BSP_HR_SPO2_MEASURE_PENDING;
}
#endif

common_patient_data_t bsp_hr_spo2_get_value(void)
{
    return b_data_buffer;
}

bsp_hr_spo2_finger_status_t bsp_hr_spo2_detect_finger(bsp_hr_spo2_t *dev)
{
    if (!dev)
    {
      return BSP_HR_SPO2_NO_FINGER;
    }

    const int NUM_SAMPLES = 10;  // number of samples for averaging
    uint64_t ir_sum = 0;
    int valid_samples = 0;
    static uint8_t confirm_count = 0;

    for (int i = 0; i < NUM_SAMPLES; i++)
    {
      drv_max30102_sample_t sample;
      if (drv_max30102_read_sample(dev->hi2c, &sample) == DRV_MAX30102_OK)
      {
        ir_sum += sample.ir;
        valid_samples++;
      }
    }

    if (valid_samples == 0)
    {
      return BSP_HR_SPO2_NO_FINGER; // sensor read failed
    }

    uint32_t ir_avg = (uint32_t)(ir_sum / valid_samples);

    // Simple threshold check
    if (ir_avg > FINGER_IR_DC_THRESHOLD)
    {
      if (++confirm_count >= 30) // require n consecutive confirmations
      {
        confirm_count = 3; // clamp
        return BSP_HR_SPO2_FINGER_DETECTED;
      }
      return BSP_HR_SPO2_NO_FINGER; // still waiting for stability
    }
    else
    {
      // reset confirm counter
      confirm_count = 0;
      return BSP_HR_SPO2_NO_FINGER;
    }
}


/* Private functions ---------------------------------------------------------*/
static void push_sample(uint32_t ir, uint32_t red)
{
  ir_buf[buf_index] = ir;
  red_buf[buf_index] = red;
  buf_index++;
  if (buf_index >= WINDOW_SIZE) {
    buf_index = 0;
    buf_full = 1;
  }
  sample_count++;
}

static int current_length(void) { return buf_full ? WINDOW_SIZE : buf_index; }


static void copy_tail(uint32_t *dst_ir, uint32_t *dst_red) {
  if (!dst_ir || !dst_red)
    return;

  int len = current_length();
  int need = PROC_LEN;
  if (len < need) {
    memset(dst_ir, 0, sizeof(uint32_t) * PROC_LEN);
    memset(dst_red, 0, sizeof(uint32_t) * PROC_LEN);
    for (int i = 0; i < len; ++i) {
      int src = (buf_index - len + i + WINDOW_SIZE) % WINDOW_SIZE;
      dst_ir[PROC_LEN - len + i] = ir_buf[src];
      dst_red[PROC_LEN - len + i] = red_buf[src];
    }
    return;
  }
  int start = (buf_index - need + WINDOW_SIZE) % WINDOW_SIZE;
  for (int i = 0; i < PROC_LEN; ++i) {
    int s = (start + i) % WINDOW_SIZE;
    dst_ir[i] = ir_buf[s];
    dst_red[i] = red_buf[s];
  }
}


static void bandpass_process(const uint32_t *in_u32, double *out, int n) {
  if (!in_u32 || !out)
    return;

  /* Bandpass filter coefficients [0.7-3 Hz] */
  static const double b_lpf[LPF_N] = {
      0.00006238698354847942, 0.00024954793419391767, 0.00037432190129087651,
      0.00024954793419391767, 0.00006238698354847942,
  };
  static const double a_lpf[LPF_N] = {
      1.00000000000000000000,  -3.50778620739078261792, 4.64090241268670666841,
      -2.74265282112037267481, 0.61053480756122369133,
  };
  static const double b_hpf[HPF_N] = {
      0.96937834471788519863,
      -1.93875668943577039727,
      0.96937834471788519863,
  };
  static const double a_hpf[HPF_N] = {
      1.00000000000000000000,
      -1.93781878374678373511,
      0.93969459512475783658,
  };

  double x[LPF_N] = {0}, y_lpf[LPF_N] = {0};
  double y_hpf[HPF_N] = {0};

  for (int i = 0; i < n; ++i) {
    /* Shift LPF state */
    for (int k = LPF_N - 1; k > 0; --k) {
      x[k] = x[k - 1];
      y_lpf[k] = y_lpf[k - 1];
    }
    x[0] = (double)in_u32[i];

    /* Apply LPF */
    double yl = 0.0;
    for (int k = 0; k < LPF_N; ++k)
      yl += b_lpf[k] * x[k];
    for (int k = 1; k < LPF_N; ++k)
      yl -= a_lpf[k] * y_lpf[k];
    y_lpf[0] = yl;

    /* Shift HPF state */
    for (int k = HPF_N - 1; k > 0; --k)
      y_hpf[k] = y_hpf[k - 1];

    /* Apply HPF */
    double yh = 0.0;
    for (int k = 0; k < HPF_N; ++k) {
      double in_k = (k == 0) ? yl : y_lpf[k];
      yh += b_hpf[k] * in_k;
    }
    for (int k = 1; k < HPF_N; ++k)
      yh -= a_hpf[k] * y_hpf[k];
    y_hpf[0] = yh;
    out[i] = yh;
  }
}


static void detrend_and_square(const double *in, double *out, int n) {
  if (!in || !out)
    return;

  double mean = 0.0;
  for (int i = 0; i < n; ++i)
    mean += in[i];
  mean /= n;
  for (int i = 0; i < n; ++i) {
    double v = in[i] - mean;
    out[i] = v * v;
  }
}


static void moving_average(const double *in, double *out, int n, int w) {
  if (!in || !out)
    return;

  int half = (w - 1) / 2;
  for (int i = 0; i < n; ++i)
    out[i] = 0.0;
  for (int i = half; i < n - half; ++i) {
    double acc = 0.0;
    for (int j = -half; j <= half; ++j)
      acc += in[i + j];
    out[i] = acc / (double)w;
  }
}


static uint32_t peak_detect_terma(const double *enh,
                                  int n,
                                  uint32_t *peak_idx,
                                  uint32_t max_peaks) {
  if (!enh || !peak_idx)
    return 0;

  static double ma_evt[PROC_LEN];
  static double ma_cycle[PROC_LEN];
  static double thr[PROC_LEN];
  memset(ma_evt, 0, sizeof(ma_evt));
  memset(ma_cycle, 0, sizeof(ma_cycle));

  moving_average(enh, ma_evt, n, W_EVT);
  moving_average(enh, ma_cycle, n, W_CYCLE);

  double mean = 0.0;
  for (int i = 0; i < n; ++i)
    mean += enh[i];
  mean /= (double)n;

  const double beta = 0.5;
  for (int i = 0; i < n; ++i)
    thr[i] = ma_cycle[i] + beta * mean;

  unsigned count = 0;
  int in_block = 0;
  int start = 0;
  for (int i = 0; i < n - 1; ++i) {
    int enter =
        (!in_block && (ma_evt[i] <= thr[i]) && (ma_evt[i + 1] > thr[i + 1]));
    int leave =
        (in_block && (ma_evt[i] > thr[i]) && (ma_evt[i + 1] <= thr[i + 1]));
    if (enter) {
      in_block = 1;
      start = i;
    }
    if (leave) {
      int stop = i;
      if (stop - start >= W_EVT) {
        int p = start;
        double pv = enh[start];
        for (int k = start; k <= stop; ++k) {
          if (enh[k] > pv) {
            pv = enh[k];
            p = k;
          }
        }
        if (count < max_peaks)
          peak_idx[count++] = (unsigned)p;
      }
      in_block = 0;
    }
  }
  return count;
}


static uint32_t estimate_hr_bpm(const uint32_t *peak_idx, uint32_t peak_cnt) {
  if (!peak_idx || peak_cnt < 2)
    return 0;

  double interval =
      (double)(peak_idx[peak_cnt - 1] - peak_idx[0]) / (double)(peak_cnt - 1);
  double period_s = interval / SAMPLE_RATE_HZ;
  if (period_s <= 0.0)
    return 0;
  period_s += 0.37;
  if (period_s <= 0.05)
    return 0;
  double hr = 60.0 / period_s;
  if (hr < 30.0 || hr > 240.0)
    return 0;
  return (uint32_t)(hr);
}


static float compute_spo2_from_ratio(const double *ir_bp,
                                     const double *red_bp,
                                     int n,
                                     const uint32_t *ir_dc_u32,
                                     const uint32_t *red_dc_u32)
{
  if (!ir_bp || !red_bp || !ir_dc_u32 || !red_dc_u32 || n <= 0)
    return 0.0f;

  double ir_mean = 0.0, red_mean = 0.0;
  for (int i = 0; i < n; ++i) {
    ir_mean += (double)ir_dc_u32[i];
    red_mean += (double)red_dc_u32[i];
  }
  ir_mean /= n;
  red_mean /= n;
  if (ir_mean < 1.0 || red_mean < 1.0)
    return 0.0f;

  double ir_ac = 0.0, red_ac = 0.0;
  for (int i = 0; i < n; ++i) {
    ir_ac += ir_bp[i] * ir_bp[i];
    red_ac += red_bp[i] * red_bp[i];
  }
  ir_ac = sqrt(ir_ac / n);
  red_ac = sqrt(red_ac / n);

  double R = (red_ac / red_mean) / (ir_ac / ir_mean);
  double spo2 = -45.060 * R * R + 30.354 * R + 104.845;
  if (spo2 >= SPO2_MAX_CLAMP)
    spo2 = SPO2_MAX_CLAMP;
  if (spo2 <= SPO2_MIN_CLAMP)
    spo2 = SPO2_MIN_CLAMP;
  return (float)spo2;
}

#ifdef MEASURE_VER_4_0_0
static unsigned peak_detect_terma_with_threshold(const double *enh, int n,
                                                 uint32_t *peak_idx,
                                                 uint32_t max_peaks,
                                                 float threshold)
{
    if (!enh || !peak_idx)
        return 0;

    unsigned count = 0;
    int last_peak = -30;

    for (int i = 1; i < n - 1; i++)
    {
        double v = enh[i];
        if ((v > threshold) && (v > enh[i - 1]) && (v > enh[i + 1]) && (i - last_peak > 25))
        {
            if (count < max_peaks)
                peak_idx[count++] = i;
            last_peak = i;
        }
    }

    return count;
}
#endif

/* End of file ---------------------------------------------------------------*/
