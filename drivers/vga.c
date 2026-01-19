#include "vga.h"
#include "font.h" 

/* VGA Portları */
#define MISC_PORT 0x3C2
#define CRTC_INDEX 0x3D4
#define CRTC_DATA 0x3D5
#define SEQ_INDEX 0x3C4
#define SEQ_DATA 0x3C5
#define GC_INDEX 0x3CE
#define GC_DATA 0x3CF
#define AC_INDEX 0x3C0
#define AC_READ 0x3C1
#define AC_WRITE 0x3C0
#define FEATURE_CTRL 0x3DA

/* 640x480x16 Mode 12h Regs */
unsigned char g_640x480x16[] =
{
/* MISC */
	0xE3,
/* SEQ */
	0x03, 0x01, 0x0F, 0x00, 0x06,
/* CRTC */
	0x5F, 0x4F, 0x50, 0x82, 0x54, 0x80, 0x0B, 0x3E,
	0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xEA, 0x0C, 0xDF, 0x28, 0x00, 0xE7, 0x04, 0xE3,
	0xFF,
/* GC */
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x0F,
	0xFF,
/* AC */
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
	0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
	0x41, 0x00, 0x0F, 0x00, 0x00
};

void write_regs(unsigned char *regs)
{
	unsigned i;

	/* write MISCELLANEOUS reg */
	port_byte_out(MISC_PORT, *regs);
	regs++;

	/* write SEQUENCER regs */
	for(i = 0; i < 5; i++)
	{
		port_byte_out(SEQ_INDEX, i);
		port_byte_out(SEQ_DATA, *regs);
		regs++;
	}

	/* write CRTC regs */
	port_byte_out(CRTC_INDEX, 0x03);
	port_byte_out(CRTC_DATA, port_byte_in(CRTC_DATA) | 0x80);
	port_byte_out(CRTC_INDEX, 0x11);
	port_byte_out(CRTC_DATA, port_byte_in(CRTC_DATA) & ~0x80);

	regs[0x03] |= 0x80;
	regs[0x11] &= ~0x80;

	for(i = 0; i < 25; i++)
	{
		port_byte_out(CRTC_INDEX, i);
		port_byte_out(CRTC_DATA, *regs);
		regs++;
	}

	/* write GRAPHICS CONTROLLER regs */
	for(i = 0; i < 9; i++)
	{
		port_byte_out(GC_INDEX, i);
		port_byte_out(GC_DATA, *regs);
		regs++;
	}

	/* write ATTRIBUTE CONTROLLER regs */
	for(i = 0; i < 21; i++)
	{
		port_byte_in(FEATURE_CTRL);
		port_byte_out(AC_INDEX, i);
		port_byte_out(AC_WRITE, *regs);
		regs++;
	}

	port_byte_in(FEATURE_CTRL);
	port_byte_out(AC_INDEX, 0x20);
}

void vga_init() {
    write_regs(g_640x480x16);
}

void put_pixel(int x, int y, int color)
{
    unsigned wd_in_bytes, mask;
    unsigned long offset, p;
    unsigned char *vga_mem = (unsigned char*)0xA0000;

    /* Koordinat Sınırları */
    if(x < 0 || x >= 640 || y < 0 || y >= 480) return;

    /* Offset Hesapla: (y * row_width) + (x / 8) */
    wd_in_bytes = VGA_WIDTH / 8; // 640/8 = 80 byte per line
    offset = wd_in_bytes * y + (x / 8);
    
    /* 0x80 = 10000000 -> x%8 kadar shift et */
    mask = 0x80 >> (x % 8);
    
    /* Graphics Controller Ayarları */
    /* Index 8: Bit Mask */
    port_byte_out(GC_INDEX, 8);
    port_byte_out(GC_DATA, mask);
    
    /* Index 1: Enable Set/Reset (Tüm plane'ler için aktif) */
    port_byte_out(GC_INDEX, 1);
    port_byte_out(GC_DATA, 0x0F); 
    
    /* Index 0: Set/Reset Value (Renk) */
    port_byte_out(GC_INDEX, 0);
    port_byte_out(GC_DATA, color);
    
    /* Read-Modify-Write (Latching) */
    /* Bellekten oku (Latch'e yükle) */
    p = vga_mem[offset]; 
    /* Belleğe yaz (Latch + Mask + Color combine edilip yazılır) */
    vga_mem[offset] = 0; 

    (void)p; // Unused variable uyarısını sustur
    
    /* Reset Defaults */
    port_byte_out(GC_INDEX, 1);
    port_byte_out(GC_DATA, 0x00);
    port_byte_out(GC_INDEX, 8);
    port_byte_out(GC_DATA, 0xFF);
}

int get_pixel(int x, int y) {
    if(x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT) return 0;

    unsigned wd_in_bytes = VGA_WIDTH / 8;
    unsigned long offset = wd_in_bytes * y + (x / 8);
    unsigned char shift = 7 - (x % 8); 
    unsigned char *vga_mem = (unsigned char*)0xA0000;
    
    int color = 0;
    
    for(int plane = 0; plane < 4; plane++) {
        // Read Map Select (GC Index 4)
        port_byte_out(GC_INDEX, 4);
        port_byte_out(GC_DATA, plane);
        
        unsigned char byte = vga_mem[offset];
        if ((byte >> shift) & 1) {
            color |= (1 << plane);
        }
    }
    
    /* Reset Defaults */
    port_byte_out(GC_INDEX, 4);
    port_byte_out(GC_DATA, 0);
    
    return color;
}

void draw_rect(int x, int y, int w, int h, int color) {
    for(int i=0; i<w; i++) {
        for(int j=0; j<h; j++) {
            put_pixel(x+i, y+j, color);
        }
    }
}

void vga_clear_screen(int color) {
    // Mode 12h'de ekran temizlemek için plane'leri tek tek veya hepsini birden yazmak gerekir.
    // Şimdilik draw_rect ile tüm ekranı boyayalım (yavaş ama güvenli).
    draw_rect(0, 0, VGA_WIDTH, VGA_HEIGHT, color);
}

void vga_draw_char(char c, int x, int y, int color, int bgcolor) {
    if ((unsigned char)c > 127) return;

    for (int i = 0; i < 16; i++) { // 16 Satır
        unsigned char row = font8x16_basic[(int)c][i]; // 8x16 Font
        for (int j = 0; j < 8; j++) {
            if ((row >> (7-j)) & 1) {
                put_pixel(x + j, y + i, color);
            } else {
                if (bgcolor != -1)
                    put_pixel(x + j, y + i, bgcolor);
            }
        }
    }
}

void vga_draw_string(char *str, int x, int y, int color, int bgcolor) {
    int cur_x = x;
    int cur_y = y;
    while(*str) {
        if (*str == '\n') {
            cur_x = x;
            cur_y += 16; // 16 piksel satır yüksekliği
        } else {
            vga_draw_char(*str, cur_x, cur_y, color, bgcolor);
            cur_x += 8;
        }
        str++;
    }
}
