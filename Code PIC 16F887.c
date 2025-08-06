#include <16f887.h>
#device     adc=10                                                                  
#fuses      nowdt,noprotect,put,INTRC              
#use        delay(clock=8M)//phai nam tren I2C, rs232               
//#use        rs232(stream=uart1,baud=9600,xmit=pin_c6,rcv=pin_c7)      
//#use        rs232(stream=uart2,baud=9600,xmit=pin_g1,rcv=pin_g2) 
#define LM35A  6
#define LM35B  7
#define Buzz      PIN_E0
#define LED_red  PIN_A5
#define LED_yel  PIN_A4
#define LED_grn  PIN_A3
#define BTN0      PIN_C0 
#define BTN1      PIN_A2

unsigned int8 led_7d[8]={0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff}, quet=0;
unsigned int16 lm35a_ng, lm35a_tp, lm35b_ng, lm35b_tp, n_10=0, n_10tam=1, t_buzz, t_blink0, t_blink1, t_blink2, dl_btn=0;
int1 cb=0, cb_tam=0, blink0=0, blink1=0;
const unsigned char ma7doan[16]= 
{  0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,
   0x80,0x90,0x88,0x83,0xc6,0xa1,0x86,0x8e};
const unsigned char ma7doanC[16]= 
{  0x3F,0x06,0x5B,0x40,0x66,0x6D,0x7D,0x07,
   0x7F,0x6F,0x77,0x7C,0x39,0x5E,0x79,0x71};
   
void set_up_port()
{
   set_tris_a(0b11000111);
   output_low(LED_red); output_low(LED_yel); output_low(LED_grn);
   output_high(buzz);
   set_tris_d(0);
   output_b(0xff);
   set_tris_b(0);
   output_b(0xff);
}

int1 btn0_c2(int1 ktnp, unsigned int16 dl)
{
   if (!input(BTN0))                       
   {   
      dl_btn++;   delay_ms(1);               
      if(dl_btn>=dl) 
      {  
         dl_btn=0;
         return 1;
      }     
      else  return 0; 
   }
   else  return 0;
}

int1 btn1_c2(int1 ktnp, unsigned int16 dl)
{
   if (!input(BTN1))                       
   {   
      dl_btn++;   delay_ms(1);               
      if(dl_btn>=dl) 
      {  
         dl_btn=0;
         return 1;
      }     
      else  return 0; 
   }
   else  return 0;
}

int1 hold=0;
int1 btn_hold()
{
   if(!input(BTN1)&&!hold)
   {
      delay_ms(2);
      hold=1;
      return 1;
   }
   else if(input(BTN1)&&hold)
   {
      hold=0;
      return 0;
   }
   else return 0;
}

void giaima_bin_2so_vitri_vn(unsigned int8 x,y, int1 xvn)
{                                        
   led_7d[y]   = ma7doan[x%10];       
   led_7d[y+1] = ma7doan[x/10%10];     
   if(xvn==true)                                                   
   {
      if (led_7d[y+1]==ma7doan[0]) led_7d[y+1]=0xff;                                 
   }
} 

void giaima_bin_3so_vitri_vn(unsigned int16 x, unsigned int8 y, int1 xvn)
{                                        
   led_7d[y]   = ma7doan[x%10];       
   led_7d[y+1] = ma7doan[x/10%10];
   led_7d[y+2] = ma7doan[x/100%10];
   if(xvn==true)
   {
      if (led_7d[y+2]==ma7doan[0])
      {
         led_7d[y+2]=0xff;
         if (led_7d[y+1]==ma7doan[0]) led_7d[y+1]=0xff;
      }
   }            
}

void quetled()
{
   
   output_b(0b11111110); output_d(led_7d[0]); delay_ms(1); output_d(0xff);
   output_b(0b11111101); output_d(led_7d[1]); delay_ms(1); output_d(0xff);
   output_b(0b11111011); output_d(led_7d[2]); delay_ms(1); output_d(0xff);
   output_b(0b11110111); output_d(led_7d[3]); delay_ms(1); output_d(0xff);
   output_b(0b11101111); output_d(led_7d[4]); delay_ms(1); output_d(0xff);
   output_b(0b11011111); output_d(led_7d[5]); delay_ms(1); output_d(0xff);
   output_b(0b10111111); output_d(led_7d[6]); delay_ms(1); output_d(0xff);
   output_b(0b01111111); output_d(led_7d[7]); delay_ms(1); output_d(0xff);
}

float doclm35(unsigned int8 solan, chan)
{
   float kq_adc;  unsigned int8 i;
   set_adc_channel(chan);               
   delay_us(20);
   kq_adc = 0;             
   for(i=0;i<solan;i++)       
   {
      kq_adc = kq_adc + read_adc();    
   }                                    
   kq_adc = kq_adc/solan;
   return kq_adc; 
}

unsigned int16 so_ng,so_tp;
void float_to_ng_2so_tp(float st)
{   
   so_ng = st/1;                               
   st = st-so_ng;      
   st = st*100;                                                         
   so_tp = st/1;   
} 

void Doc_xuly_lm35ab(unsigned int8 slan)
{    
   float lm35a_b;    
   lm35a_b = doclm35(slan,LM35A); 
   lm35a_b = lm35a_b/2.046;  
   float_to_ng_2so_tp(lm35a_b);     
   lm35a_ng = so_ng; 
   lm35a_tp = so_tp;
   lm35a_b = doclm35(slan,LM35B); 
   lm35a_b = lm35a_b/2.046;  
   float_to_ng_2so_tp(lm35a_b);     
   lm35b_ng = so_ng; 
   lm35b_tp = so_tp; 
}

void hienthi_nhietdo()
{
   if(cb==0)
   {
      led_7d[7]=ma7doan[0];
      led_7d[6]=ma7doan[1];
      led_7d[5]=0b10111111;
      giaima_bin_3so_vitri_vn(lm35a_ng,2,0);
      giaima_bin_2so_vitri_vn(lm35a_tp,0,0);
      led_7d[2]=led_7d[2]&0x7f;
   }
   else if(cb==1)
   {
      led_7d[7]=ma7doan[0];
      led_7d[6]=ma7doan[2];
      led_7d[5]=0b10111111;
      giaima_bin_3so_vitri_vn(lm35b_ng,2,0);
      giaima_bin_2so_vitri_vn(lm35b_tp,0,0);
      led_7d[2]=led_7d[2]&0x7f;
   }
}

void hienthi_nhapnhay()
{
   if(blink0&&blink1)
   {
      if(t_blink0%100==0)
      {
         led_7d[7]=ma7doan[0];
         led_7d[6]=ma7doan[1];
         led_7d[5]=0b10111111;
         led_7d[4]=ma7doan[0];
         led_7d[3]=ma7doan[2];
         led_7d[2]=0b10111111;
         led_7d[1]=0xc0;
         led_7d[0]=0b11000111;
      }
      else if(t_blink0%50==0) for(unsigned int8 i=0; i<8; i++) led_7d[i]=0xff;
   }
   else if(blink0)
   {
      cb=0;
      if(t_blink0%100==0) hienthi_nhietdo();
      else if(t_blink0%50==0) for(unsigned int8 i=0; i<8; i++) led_7d[i]=0xff;
      
   }
   else if(blink1)
   {
      cb=1;
      if(t_blink1%100==0) hienthi_nhietdo();
      else if(t_blink1%50==0) for(unsigned int8 i=0; i<8; i++) led_7d[i]=0xff;
      
   }
}

void buzzer()
{
   if(t_buzz%500==0) output_low(buzz);
   else if(t_buzz%250==0) output_high(buzz);
}

void status_led()
{
   if(lm35a_ng>80 || lm35b_ng>80) {output_high(LED_red); output_low(LED_yel); output_low(LED_grn);}
   else if(lm35a_ng>60 || lm35b_ng>60) {output_low(LED_red); output_high(LED_yel); output_low(LED_grn);}
   else {output_low(LED_red); output_low(LED_yel); output_high(LED_grn);}
}

void check_qua_nhiet()
{
   if(lm35a_ng>80)
   {
      blink0=1;
   }
   else {blink0=0; t_blink0=0; t_blink2=0;}
   if(lm35b_ng>80)
   {
      blink1=1;
   }
   else {blink1=0; t_blink1=0; t_blink2=0; output_high(buzz);}
}

void main()
{
   set_up_port();
   setup_adc(ADC_CLOCK_DIV_2);
   setup_adc_ports(sAN0|sAN1|VSS_VDD);
   setup_timer_1(T1_internal|T1_div_by_8);
   set_timer1(-6250);
   enable_interrupts(Global);
   enable_interrupts(INT_Timer1);

   while(true)
   {
      if(btn_hold()==1){cb=~cb;}
      if((n_10%50==0&&n_10tam!=n_10) || cb_tam!=cb)      
      {
      cb_tam=cb;
      n_10tam=n_10;
      Doc_xuly_lm35ab(10);
      check_qua_nhiet();
      }
      if(blink0||blink1) {hienthi_nhapnhay(); buzzer();}
      else hienthi_nhietdo();
      status_led();
      quetled();
   }
}

#int_timer1
void Nx10ms()
{
   n_10++;
   t_blink0++;
   t_blink1++;
   t_blink2++;
   if(blink0||blink1) t_buzz++; else t_buzz=0;
   if(n_10==200) n_10=0;
   if(t_buzz==1000) t_buzz=0;
   if(t_blink0==1000) t_blink0=0;
   if(t_blink1==1000) t_blink1=0;
   if(t_blink2==1000) t_blink2=0;
   set_timer1(-6250);
}
