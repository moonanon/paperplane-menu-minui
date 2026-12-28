/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Copyright (C) 2026 moonanon. Draws a font at the sizes the menu uses and prints them as a C header (mui_font.h). */
#include <stdio.h>
#include <stdlib.h>
#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"
int main(int c,char**v){FILE*f=fopen(v[1],"rb");static unsigned char b[1<<20];if(!f||!fread(b,1,sizeof b,f))return 1;stbtt_fontinfo i;if(!stbtt_InitFont(&i,b,stbtt_GetFontOffsetForIndex(b,0)))return 2;
puts("/* BPreplay Bold (c) Magenta / George Triantafyllakos, SIL Open Font License: glyphs drawn by genfont.c. */");
int sz[]={32,24,22,20};for(int k=0;k<4;k++){int px=sz[k];float s=stbtt_ScaleForMappingEmToPixels(&i,px);int a,d,l;stbtt_GetFontVMetrics(&i,&a,&d,&l);
static unsigned char cov[1<<20];int n=0;printf("static struct pp_aafont mui_f%d = { .px = %d, .ascent = %d, .descent = %d, .line_h = %d, .g = {\n",px,px,(int)(a*s+.5f),(int)(-d*s+.5f),(int)((a-d+l)*s+.5f));
for(int cp=32;cp<256;cp++){int g=stbtt_FindGlyphIndex(&i,cp);if(!g)g=stbtt_FindGlyphIndex(&i,'?');int adv,lsb,x0,y0,x1,y1;stbtt_GetGlyphHMetrics(&i,g,&adv,&lsb);stbtt_GetGlyphBitmapBox(&i,g,s,s,&x0,&y0,&x1,&y1);int w=x1-x0,h=y1-y0;if(w>0&&h>0)stbtt_MakeGlyphBitmap(&i,cov+n,w,h,w,s,s,g);else w=h=0;
printf("{%d,%d,%d,%d,%d,%d},%s",n,w,h,x0,-y0,(int)(adv*s+.5f),cp%8==7?"\n":"");n+=w*h;}
printf("}, .cov_len = %d };\nstatic const uint8_t mui_c%d[] = {",n,px);for(int j=0;j<n;j++)printf("%s%d,",j%32?"":"\n",cov[j]);puts("};");}return 0;}
