// #include<reg51.h>			//Large编译，否则xdata异常
#include<STC12C5A60S2.h>
#include<common.h>  //公用定义

//sfr P4=0xc0;

u8 bdata DATA;
sbit D_7=DATA^7;
sbit D_6=DATA^6;
sbit D_5=DATA^5;
sbit D_4=DATA^4;
sbit D_3=DATA^3;
sbit D_2=DATA^2;
sbit D_1=DATA^1;
sbit D_0=DATA^0;

bit LCD_big;
bit LCD_light=1;
bit LCD_reverse;
u8 LCD_vop=42;


/*************************************************/
//LCD引脚定义
//sbit CS=P4^4;
//sbit RST=P4^6;
//sbit RS=P4^5;								  
//sbit SDA=P0^7;							   
//sbit CLK=P0^6;
//sbit LEDA=P2^5;


sbit CS=P0^6;//
sbit RST=P4^6;//RST,PIN29,P4.6
sbit RS=P0^7;//DC,PIN30,P0.7								  
sbit SDA=P4^5;//D1,PIN27,P4.5   
sbit CLK=P4^4;//D0,PIN26,P4.4
sbit LEDA=P2^5;//

//sbit CS=P0^6;
//sbit RST=P0^7;
//sbit RS=P4^6;								  
//sbit SDA=P4^5;							   
//sbit CLK=P4^4;
//sbit LEDA=P2^5;


void oled_delay1ms()		//@12.000MHz
{
	unsigned char i, j;
	i = 12;
	j = 168;
	do
	{
		while (--j);
	} while (--i);
}

void oled_delay_ms(u16 i)	//延时毫秒
{
	while(i--)
	oled_delay1ms();
}


/***********************************************/
//12864液晶操作函数
void LCD(u8 D)  //F_LCD
{
 	DATA=D;
	CLK=0;SDA=D_7;CLK=1;
 	CLK=0;SDA=D_6;CLK=1;
 	CLK=0;SDA=D_5;CLK=1;
	CLK=0;SDA=D_4;CLK=1;
	CLK=0;SDA=D_3;CLK=1;
	CLK=0;SDA=D_2;CLK=1;
	CLK=0;SDA=D_1;CLK=1;
	CLK=0;SDA=D_0;CLK=1;
	CLK=0;
}


void location(u8 x,u8 y)//F_location
{
	RS=0;
	if(LCD_reverse)
	{
		if(LCD_big)x+=3;
		else x+=4;
	}
	else
	{
		if(LCD_big)x++;	
	}
	
	LCD(0xb0+y);
	LCD(((x>>4)&0x0f)+0x10);
	LCD(x&0x0f);
	RS=1;
}

void LCD_ON()
{CS=0;}

void LCD_OFF()
{CS=1;}

void LCD_clean(u8 x,u8 y,u8 length,u8 width)//清空指定区域 F_LCD_clean
{
	u8 i,j;
  for(i=0;i<width;i++)
  {
		location(x,i+y);
		for(j=0;j<length;j++)
	  LCD(0);
  }
}

void LCD_init()
{
  LCD_ON();
	
	RST=0;
  oled_delay_ms(200);
  RST=1;
  oled_delay_ms(100);
  RS=0;
	
	LCD(0xAE );//--turn off oled panel
	LCD(0x00 );//---set low column address
	LCD(0x10 );//---set high column address
	LCD(0x40 );//--set start line address  Set Mapping RAM Display Start Line (0x00~0x3F)
	LCD(0x81 );//--set contrast control register
	LCD(0xCF ); // Set SEG Output Current Brightness
	LCD(0xA1 );//--Set SEG/Column Mapping     0xa0左右反置 0xa1正常
	LCD(0xC8 );//Set COM/Row Scan Direction   0xc0上下反置 0xc8正常
	LCD(0xA6 );//--set normal display
	LCD(0xA8 );//--set multiplex ratio(1 to 64)
	LCD(0x3f );//--1/64 duty
	LCD(0xD3 );//-set display offset	Shift Mapping RAM Counter (0x00~0x3F)
	LCD(0x00 );//-not offset
	LCD(0xd5 );//--set display clock divide ratio/oscillator frequency
	LCD(0x80 );//--set divide ratio, Set Clock as 100 Frames/Sec
	LCD(0xD9 );//--set pre-charge period
	LCD(0xF1 );//Set Pre-Charge as 15 Clocks & Discharge as 1 Clock
	LCD(0xDA );//--set com pins hardware configuration
	LCD(0x12 );
	LCD(0xDB );//--set vcomh
	LCD(0x40 );//Set VCOM Deselect Level
	LCD(0x20 );//-Set Page Addressing Mode (0x00/0x01/0x02)
	LCD(0x02 );//
	LCD(0x8D );//--set Charge Pump enable/disable
	LCD(0x14 );//--set(0x10) disable
	LCD(0xA4 );// Disable Entire Display On (0xa4/0xa5)
	LCD(0xA6 );// Disable Inverse Display On (0xa6/a7) 

//  LCD(0xe2);//软复位
//	Delay1ms();
//  
//  LCD(0x2c);
//	LCD(0x2e);
//	LCD(0x2f);//开启升压
//  LCD(0x23);//粗调对比度
//  LCD(0x81);//微调对比度
//  LCD(LCD_vop);
//	
//	LCD(0xa0);//从左到右
//  LCD(0xa2);//偏压1:9 
//	LCD(0xa4);//正常显示
//	LCD(0xa6);//正显 
//  LCD(0xc8);//从上到下
  
	if(LCD_big)LCD(0x60);//起始行2
  else LCD(0x40);//起始行1
  LCD(0xaf);
  RS=1;
	
  LCD_clean(0,0,128,8);
  LCD_OFF();
 
}

void send(u8 k) //F_send
{
	u8 j;
	for(j=0;j<6;j++)
   	LCD(font[k-32][j]);		
}

void send2(u8 k,u8 x,u8 y)		 //写大字母 F_send2
{
	u8 i;
	k-=32;
	location(x,y);
	for(i=0;i<8;i++)
	{
		LCD(font_big[k][i]);	
	}
	location(x,y+1);
	for(i=8;i<16;i++)
	{
		LCD(font_big[k][i]);	
	}
}

/**
写大字母，反显
*/
void send2_rev(u8 k,u8 x, u8 y)  //F_send2_rev
{
	u8 i;
	k-=32;
	location(x,y);
	for(i=0;i<8;i++)
	{
		LCD(~font_big[k][i]);	
	}
	location(x,y+1);
	for(i=8;i<16;i++)
	{
		LCD(~font_big[k][i]);	
	}
}

void send2_hex(u8 k,u8 x,u8 y)  //F_send2_hex
{
	u8 i;
	if(k>9)
	{
		k+=23;
		location(x,y);
		for(i=0;i<8;i++)
		{
			LCD(font_big[k][i]);	
		}
		location(x,y+1);
		for(i=8;i<16;i++)
		{
			LCD(font_big[k][i]);	
		}
	}
	else
	{
		k+=16;
		location(x,y);
		for(i=0;i<8;i++)
		{
			LCD(font_big[k][i]);	
		}
		location(x,y+1);
		for(i=8;i<16;i++)
		{
			LCD(font_big[k][i]);	
		}
	}
	
}

void send3(u8 *p,u8 x,u8 y)		 //写汉字F_send3
{
	u8 i;
	location(x,y);
	for(i=0;i<12;i++)
	{
		LCD(*p),p++;	
	}
	location(x,y+1);
	for(i=0;i<12;i++)
	{
		LCD(*p),p++;	
	}
}

void write0(u8 *d,u8 x,u8 y)			//显示汉字串 F_write0
{

	while(*d)
	{		
		send3(hzk[*d],x,y);
		d++;x+=12;
	}

}
/*
void write2(u8 x,u8 y)			//显示大字母
{
	u8 *d;
	d=word;
	while(*d)
	{		
		send2(*d,x,y);
		d++;x+=8;
	}

}*/


void photo(u8 *p,u8 x,u8 y,u8 length,u8 width)//显示指定大小的图片 F_photo
{
  u8 i,j;
  for(i=0;i<width;i++)
  {
		location(x,i+y);
		for(j=0;j<length;j++)
	  LCD(*p),p++;
  }  	
}



void warning(u8 x,u8 y,u8 W)//警告 F_warning
{
	location(x,y);
	if(W)
	{
		LCD(0x40);LCD(0x60);LCD(0x50);LCD(0x48);LCD(0x44);LCD(0x42);LCD(0x6d);
		LCD(0x42);LCD(0x44);LCD(0x48);LCD(0x50);LCD(0x60);LCD(0x40);	
	}
	else
	{
		LCD(0x00);LCD(0x00);LCD(0x00);LCD(0x00);LCD(0x00);LCD(0x00);LCD(0x00);
		LCD(0x00);LCD(0x00);LCD(0x00);LCD(0x00);LCD(0x00);LCD(0x00);
	}
	
}

void write_num100(int num,u8 x,u8 y,u8 c)//写1000内数字，c为类型选择 F_write_num100
{
	if(c=='-'||c=='/'||c=='#')
	{
		if(num>0)send2('+',x-8,y);
		else if(num<0)num=-num,send2('-',x-8,y);
		else send2(' ',x-8,y);
	}
	if(num>99)send2(num/100+48,x,y);
	else send2(' ',x,y);
	send2(num%100/10+48,x+8,y);
	if(c=='.'||c=='#')
	{
		send2('.',x+16,y);
		send2(num%10+48,x+24,y);
		if(c=='#')send2('%',x+32,y);
		
	}
	else
	{
		send2(num%10+48,x+16,y);
		if(c=='%'||c=='/')send2('%',x+24,y);
	}
	
}

void write_num1000(int num,u8 c)//写10000内数字 F_write_num1000
{		
	
	if(num>999)
	{
		if(c==0)send(49);
		else num/=10;
		
		send(num%1000/100+48);							
		send(num%100/10+48);
			if(c=='.')LCD(0x00),LCD(0x40);			
		send(num%10+48);
	}
	else 
	{
		if(c==0)send(' ');
		else if(c=='-')
		{
			if(num>0)send('+');
			else if(num<0)num=-num,send('-');
			else send(' ');
		}
		send(num%1000/100+48);
			if(c=='.')LCD(0x00),LCD(0x40);				
		send(num%100/10+48);			
		send(num%10+48);
	}	
		
}
