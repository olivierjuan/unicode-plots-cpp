# Plots

Every constructor lives in `unicodeplots/interface.hpp` and returns a `Plot`.
All of them take a trailing `const Options&`; see the
[API reference](api.md#unicodeplotsoptionshpp) for the fields.

```cpp
using namespace unicodeplots;
```

## lineplot

```cpp
Plot lineplot(const std::vector<double>& x, const std::vector<double>& y,
              const std::vector<double>* z, const Options& o);

void lineplot_add(Plot& p, const std::vector<double>& x, const std::vector<double>& y,
                  const std::vector<double>* z, ColorType color,
                  const std::string& name, int head_tail, double head_tail_frac);

void lineplot_add(Plot& p, const std::vector<std::vector<double>>& x,
                  const std::vector<std::vector<double>>& y,
                  const std::vector<ColorType>& colors, const std::string& name);

void vline_add(Plot& p, double x, const std::vector<double>* y, ColorType color);
void hline_add(Plot& p, double y, const std::vector<double>* x, ColorType color);
```

`z` may be `nullptr` for 2-D. `head_tail` is `0` (none), `1` (head), `2`
(tail), `3` (both); `head_tail_frac` is the fraction of the series the dots
cover.

Stair-stepped lines can be computed using `compute_stair_lines(X, Y, post_style)`.

```
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀lineplot⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀       
        ┌────────────────────────────────────────┐       
      1 │⠉⠓⢆⠀⠀⠀⡰⠊⠉⠉⠓⢆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡰⠊⠉⠀⠀⠀⠀│ sin(x)
        │⠀⠀⠈⠱⣀⠎⠀⠀⠀⠀⠀⠈⠱⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠎⠀⠀⠀⠀⠀⠀⠀│ cos(x)
        │⠀⠀⠀⢀⠗⡄⠀⠀⠀⠀⠀⠀⠀⠑⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠇⠀⠀⠀⠀⠀⠀⠀⠀│       
        │⠀⠀⢀⠎⠀⢱⠀⠀⠀⠀⠀⠀⠀⠀⠱⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀│       
        │⠀⢀⡎⠀⠀⠀⢳⠀⠀⠀⠀⠀⠀⠀⠀⢳⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡎⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│       
        │⠀⡜⠀⠀⠀⠀⠀⢇⠀⠀⠀⠀⠀⠀⠀⠀⢇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡜⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│       
        │⡰⠁⠀⠀⠀⠀⠀⠈⢆⠀⠀⠀⠀⠀⠀⠀⠈⢆⠀⠀⠀⠀⠀⠀⠀⠀⠀⡰⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│       
   y    │⠧⠤⠤⠤⠤⠤⠤⠤⠼⡤⠤⠤⠤⠤⠤⠤⠤⠼⡤⠤⠤⠤⠤⠤⠤⠤⢤⠧⠤⠤⠤⠤⠤⠤⠤⢤⠤⠤⠤⠤│       
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠱⡀⠀⠀⠀⠀⠀⠀⠀⠱⡀⠀⠀⠀⠀⠀⢀⠎⠀⠀⠀⠀⠀⠀⠀⢀⠇⠀⠀⠀⠀│       
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢣⠀⠀⠀⠀⠀⠀⠀⠀⢣⠀⠀⠀⠀⠀⡎⠀⠀⠀⠀⠀⠀⠀⠀⡎⠀⠀⠀⠀⠀│       
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢇⠀⠀⠀⠀⠀⠀⠀⠈⢇⠀⠀⠀⡼⠀⠀⠀⠀⠀⠀⠀⠀⡼⠀⠀⠀⠀⠀⠀│       
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⣆⠀⠀⠀⠀⠀⠀⠀⠈⣆⠀⡰⠁⠀⠀⠀⠀⠀⠀⠀⡰⠁⠀⠀⠀⠀⠀⠀│       
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⡆⠀⠀⠀⠀⠀⠀⠀⠈⡶⠁⠀⠀⠀⠀⠀⠀⠀⡰⠁⠀⠀⠀⠀⠀⠀⠀│       
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢆⠀⠀⠀⠀⠀⢀⡰⠉⢆⠀⠀⠀⠀⠀⢀⡰⠁⠀⠀⠀⠀⠀⠀⠀⠀│       
     -1 │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠱⢄⣀⣀⡤⠎⠀⠀⠀⠱⢄⣀⣀⡤⠎⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│       
        └────────────────────────────────────────┘       
        ⠀0⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀7⠀       
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀x⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
```

*See [Examples: lineplot](examples.md#lineplot) for the complete runnable program.*

## scatterplot

```cpp
Plot scatterplot(const std::vector<double>& x, const std::vector<double>& y,
                 const std::vector<double>* z, const Options& o);
```

Markers are per-point annotations, built by drawing points and then annotating
them onto the canvas using `annotate()`.

Marker names (as used by Julia's `marker = ...`): `circle`, `rect`, `diamond`,
`hexagon`, `cross`, `xcross`, `utriangle`, `dtriangle`, `rtriangle`,
`ltriangle`, `pentagon`, `star4`, `star5`, `star6`, `star8`, `vline`, `hline`,
`+`, `x`. Use `marker_from_name` to map a name to a `Marker`.

```
      ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀scatterplot⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀      
      ┌────────────────────────────────────────────────────────────┐      
    1 │⠀⠀⠀⚬⚬⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⚬⚬⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ sin  
      │⠀⠀⚬⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⚬⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ cos/2
      │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │◇⚬⠀⠀⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀◇◇◇⚬⠀⠀⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀◇◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⚬⠀◇⠀⠀⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⚬⠀◇⠀⠀⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⚬⠤⠤⠤◇⠤⠤⠤⠤⚬⠤⠤⠤⠤◇⠤⠤⠤⚬⠤⠤⠤⠤◇⠤⠤⠤⠤⚬⠤⠤⠤◇⠤⠤⠤⠤⚬⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤│      
      │⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⚬⠀◇⠀⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⚬⠀◇⠀⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⠀⠀⠀⠀⠀⠀⠀⠀◇◇◇⚬⠀⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀◇◇◇⚬⠀⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⚬⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⚬⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
   -1 │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⚬⚬⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⚬⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      └────────────────────────────────────────────────────────────┘      
      ⠀0⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀20⠀
```

*See [Examples: scatterplot](examples.md#scatterplot) for the complete runnable program.*

## barplot

```cpp
Plot barplot(const std::vector<std::string>& text,
             const std::vector<double>& heights, const Options& o);

void barplot_addrow(Plot& p, const std::vector<double>& heights,
                    const std::vector<ColorType>& colors);
```

Horizontal bars. `o.maximum` fixes the scale maximum; `o.color` sets the bar
colour when it is not `INVALID_COLOR`. Use `barplot_addrow` to append additional rows.

```
                           barplot                  
         ┌                                        ┐ 
   alpha ┤■■■■ 0.1                                  
    beta ┤■■■■■■■■■■■■■■■■■■■ 0.5                   
   gamma ┤■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■ 0.9   
   delta ┤■■■■■■■■■■■■ 0.3                          
         └                                        ┘ 
                           barplot                  
         ┌                                        ┐ 
   alpha ┤■■■■ 0.1                                  
    beta ┤■■■■■■■■■■■■■■■■■■■ 0.5                   
   gamma ┤■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■ 0.9   
   delta ┤■■■■■■■■■■■■ 0.3                          
         ┤■■■■■■■■■■■■■■■■■■■■■■■■■■■ 0.7           
         ┤■■■■■■■■ 0.2                              
         └                                        ┘
```

*See [Examples: barplot](examples.md#barplot) for the complete runnable program.*

## histogram

```cpp
Plot histogram(const std::vector<double>& x, bool closed_right, bool vertical,
               bool stats, int nbins, const Options& o);
```

`closed_right` selects which bin edge is inclusive, `vertical` flips the
orientation, `stats` appends a mean/median/… column, `nbins = 0` lets the
implementation choose.

```
                                 histogram                 
                ┌                                        ┐ 
   [-3.5, -3.0) ┤▎ 2                                       
   [-3.0, -2.5) ┤▍ 4                                       
   [-2.5, -2.0) ┤██▍ 26                                    
   [-2.0, -1.5) ┤███████▋ 87                               
   [-1.5, -1.0) ┤██████████████▊ 170                       
   [-1.0, -0.5) ┤██████████████████████████▌ 303           
   [-0.5,  0.0) ┤████████████████████████████████▊ 375     
   [ 0.0,  0.5) ┤███████████████████████████████████  399  
   [ 0.5,  1.0) ┤█████████████████████████▎ 287            
   [ 1.0,  1.5) ┤██████████████████▌ 211                   
   [ 1.5,  2.0) ┤███████▉ 91                               
   [ 2.0,  2.5) ┤██▊ 33                                    
   [ 2.5,  3.0) ┤▊ 10                                      
   [ 3.0,  3.5) ┤▎ 2                                       
                └                                        ┘ 
                                   value
```

*See [Examples: histogram](examples.md#histogram) for the complete runnable program.*

## boxplot

```cpp
Plot boxplot(const std::vector<std::string>& text,
             const std::vector<std::vector<double>>& data, const Options& o);

void boxplot_add(Plot& p, const std::vector<double>& d,
                 const std::string& name, ColorType color = INVALID_COLOR);
```

`o.series_colors` colours the boxes; otherwise `color` / the colour cycle is
used. Additional series can be added with `boxplot_add`.

```
                             boxplot                  
           ┌                                        ┐ 
                          ╷ ┌───┬──┐╷                 
   series1                ├─┤   │  ├┤                 
                          ╵ └───┴──┘╵                 
                          ╷ ┌──┬───┐╷                 
   series2                ├─┤  │   ├┤                 
                          ╵ └──┴───┘╵                 
                          ╷┌───┬──┐ ╷                 
   series3                ├┤   │  ├─┤                 
                          ╵└───┴──┘ ╵                 
           └                                        ┘ 
            -4                 0                   4
```

*See [Examples: boxplot](examples.md#boxplot) for the complete runnable program.*

## densityplot

```cpp
Plot densityplot(const std::vector<double>& x, const std::vector<double>& y,
                 const Options& o);
```

2-D histogram smoothed onto a `Density` canvas.

```
                      densityplot                
      ┌────────────────────────────────────────┐ 
    4 │                                        │ 
      │                                        │ 
      │                                        │ 
      │                       ░    ░           │ 
      │                  ░░░░░░░░░░            │ 
      │                ░░░░▒▒▒░▒▒░░░           │ 
      │             ░░░░▒▓▓█▓▓▒▒▒▒░░░          │ 
      │            ░░▒▒▓▓▓█▓█▓▒░░░░░           │ 
      │          ░░░▒▒▒▒▒█▓▓▓▓▒░░░░            │ 
      │         ░░░░░▒▒▒▒▒▒░░░░░               │ 
      │            ░░░░░░░░░░                  │ 
      │               ░                        │ 
      │                                        │ 
      │                                        │ 
   -4 │                                        │ 
      └────────────────────────────────────────┘ 
       -4                                     4
```

*See [Examples: densityplot](examples.md#densityplot) for the complete runnable program.*

## heatmap

```cpp
struct HeatmapArgs {
    std::vector<double> A;   // row-major nrow x ncol
    std::vector<double> rgb; // planar 3 x nrow x ncol, for RGB input
    int nrow = 0, ncol = 0;
    Lim zlim{0, 0};
    double yoffset = 0.0, xoffset = 0.0;
    std::optional<double> yfact, xfact;
    bool array = false;
};

Plot heatmap(const HeatmapArgs& a, const Options& o);
```

Renders a 2-D matrix as coloured blocks with an optional colorbar.

```
                    heatmap                  
      ┌────────────────────────────────┐  2  
   24 │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ ┌──┐
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
    1 │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ └──┘
      └────────────────────────────────┘ -2  
       1                             32
```

*See [Examples: heatmap](examples.md#heatmap) for the complete runnable program.*

## contourplot

```cpp
Plot contourplot(const std::vector<double>& x, const std::vector<double>& y,
                 const std::vector<double>& A, int nx, int ny, const Options& o,
                 double xstep = 0.0, double ystep = 0.0);
```

`A` is `nx * ny` row-major. `o.levels` sets the number of iso-lines;
`xstep`/`ystep` give the sampling step (0 = derive from the axes).

```
      ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀contourplot⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀     
      ┌────────────────────────────────────────┐  1  
    2 │⠀⠉⠑⠒⠒⠒⠊⠉⠀⡠⠞⠀⠀⠘⠤⣀⠈⠉⠒⠒⠒⠒⠊⠁⢀⡤⠎⠀⠀⠳⢄⡀⠉⠉⠒⠒⠒⠒⠉⠀│ ┌──┐
      │⠉⠉⠉⣉⣉⡉⠉⠉⠉⠀⠀⠀⠀⠀⠀⠀⠉⠉⠉⣉⣉⡉⠉⠉⠁⠀⠀⠀⠀⠀⠀⠈⠉⠉⠉⣉⣉⠉⠉⠉│ │▄▄│
      │⠉⢉⣉⣁⣀⣈⣉⠉⠉⠒⢄⠀⠀⢠⠔⠋⠉⢉⣉⣀⣀⣈⡉⠉⠉⠲⡄⠀⠀⡠⠔⠋⠉⣉⣉⣀⣀⣉⡉⠉│ │▄▄│
      │⡔⠁⠀⠀⠀⠀⠀⠑⢆⠀⠘⡄⠀⡎⠀⢀⠖⠁⠀⠀⠀⠀⠈⠑⡄⠀⢸⠀⢀⠇⠀⡠⠊⠁⠀⠀⠀⠀⠈⢣│ │▄▄│
      │⠀⠀⠀⠀⠀⠀⠀⠀⢸⠀⠀⡇⠀⡇⠀⡏⠀⠀⠀⠀⠀⠀⠀⠀⢸⠀⢸⠀⢸⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
      │⢆⡀⠀⠀⠀⠀⠀⣀⠞⠀⢠⠃⠀⢇⠀⠸⢄⡀⠀⠀⠀⠀⢀⣠⠇⠀⣸⠀⠘⡆⠀⠣⢄⠀⠀⠀⠀⠀⢀⡰│ │▄▄│
      │⣀⠈⠉⠑⠒⠊⠉⠁⣀⡤⠎⠀⠀⠘⠦⣀⣀⠈⠉⠒⠒⠊⠉⢀⣀⡤⠃⠀⠀⠑⠤⣀⡀⠉⠉⠒⠒⠉⠉⢀│ │▄▄│
      │⠀⣉⣉⣉⣉⣉⣉⣉⠀⠀⠀⠀⠀⠀⠀⠀⠀⣉⣉⣉⣉⣉⣉⡁⠀⠀⠀⠀⠀⠀⠀⠀⢈⣉⣉⣉⣉⣉⣉⡁│ │▄▄│
      │⠉⣀⣀⡤⠤⢄⣀⡀⠉⠓⢆⠀⠀⢠⠖⠉⠉⢀⣀⠤⠤⢄⡀⠈⠉⠓⡄⠀⠀⢠⠒⠉⠁⣀⣀⠤⠤⣀⣀⠈│ │▄▄│
      │⠖⠁⠀⠀⠀⠀⠀⠉⢢⠀⠘⡄⠀⡎⠀⢠⠊⠁⠀⠀⠀⠀⠈⠑⡆⠀⢹⠀⢠⠇⠀⡔⠊⠀⠀⠀⠀⠀⠈⠱│ │▄▄│
      │⠀⠀⠀⠀⠀⠀⠀⠀⢸⠀⠀⡇⠀⡇⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀⢸⠀⢸⠀⢸⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
      │⠧⣀⠀⠀⠀⠀⠀⣠⠞⠀⢠⠃⠀⢇⠀⠘⢆⣀⠀⠀⠀⠀⢀⡠⠃⠀⢸⠀⠘⡆⠀⠓⢄⡀⠀⠀⠀⠀⢀⡼│ │▄▄│
      │⣀⣈⣉⡉⠉⢉⣉⣀⣀⠤⠊⠀⠀⠘⠢⣄⣀⣈⣉⠉⠉⢉⣁⣀⣀⠴⠃⠀⠀⠙⠢⣄⣀⣉⣉⠉⠉⣉⣁⣀│ │▄▄│
      │⣀⣀⣀⣉⣉⣁⣀⣀⣀⠀⠀⠀⠀⠀⠀⠀⣀⣀⣀⣉⣉⣁⣀⣀⡀⠀⠀⠀⠀⠀⠀⢀⣀⣀⣀⣉⣉⣀⣀⣀│ │▄▄│
   -2 │⠀⣀⠤⠤⠤⠤⢄⣀⠀⠙⢆⠀⠀⣠⠒⠉⢀⣀⠤⠤⠤⠤⢄⡀⠈⠓⡆⠀⠀⡰⠊⠁⣀⣀⠤⠤⠤⠤⣀⠀│ └──┘
      └────────────────────────────────────────┘ -1  
      ⠀-2⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀2⠀
```

*See [Examples: contourplot](examples.md#contourplot) for the complete runnable program.*

## surfaceplot

```cpp
struct SurfaceArgs {
    std::vector<double> x, y;  // meshgrid inputs (empty -> use A's axes)
    std::vector<double> A;     // m x n row-major, m = x.size(), n = y.size()
    int zscale_mode = 0;       // 0 = :aspect, 1 = :identity, 2 = explicit
    double zmin = 0.0, zmax = 1.0;
    bool cmapped = true;
    ColorType color = INVALID_COLOR;
    bool lines = false;
    std::string colormap = "viridis";
};

Plot surfaceplot(const SurfaceArgs& s, const Options& o);
```

`zscale_mode`: `0` scales the z axis to the aspect ratio, `1` keeps it
identity, `2` uses `zmin`/`zmax`. `lines = true` draws the wireframe instead of
the shaded surface.

```
    ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀surfaceplot⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀     
    ┌────────────────────────────────────────┐  20 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ ┌──┐
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⡾⣿⡿⣷⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣴⣿⣾⣷⣽⣿⣿⣧⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣸⣿⣿⣾⣿⣿⣿⣿⣿⣇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣿⡿⡿⡿⠿⣿⠟⡿⢿⣿⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣼⣫⠳⣌⢌⢌⠔⣨⠔⡣⣻⣧⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠸⣿⢽⡳⣔⢦⠢⢊⢔⢎⢎⢽⣾⠇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠹⣿⢏⢣⡡⡣⡗⡡⡗⣳⣽⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠯⣗⢝⢎⢜⢮⢺⡺⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠪⡗⡩⣗⠝⡕⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⣀⠤⠧⢄⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⡮⢊⠎⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠐⠉⠀⠀⠀⠀⠈⠑⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ └──┘
    └────────────────────────────────────────┘ -4
```

*See [Examples: surfaceplot](examples.md#surfaceplot) for the complete runnable program.*

## isosurface

```cpp
Plot isosurface(const std::vector<double>& x, const std::vector<double>& y,
                const std::vector<double>& z, const std::vector<double>& V,
                int nx, int ny, int nz, const Options& o);
```

`V` is `nx * ny * nz` row-major with `i` fastest. Marching cubes;
`o.centroid` plots triangle centroids, `o.cull` hides back faces, `o.legacy`
selects the legacy lookup table.

```
    ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀isosurface⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀ 
    ┌────────────────────────────────────────┐ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⢀⠤⠠⠔⠀⡂⠢⠄⡤⡀⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡐⠖⠩⠀⢈⠀⠁⠀⠄⠈⠀⡁⠀⠍⠲⢂⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠐⠇⠀⠓⠤⠀⢀⠀⠁⠀⠄⠈⠀⡀⠀⠤⠚⠀⠸⠂⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⣼⠀⠔⢄⠄⢀⠀⠁⠐⠒⠀⠀⠒⠂⠈⠀⡀⠠⡠⠢⠀⣧⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠎⠐⠠⠀⠀⠈⠐⠰⠀⠀⠠⠆⠀⠀⠆⠂⠁⠀⠀⠄⠂⠱⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⢳⡁⠠⠀⡈⠀⠐⠀⠠⡄⠀⠀⢠⠄⠀⠂⠀⢁⠀⠄⢈⠜⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠠⣐⠀⠄⠀⡁⠀⠀⠒⠀⠀⠒⠀⠀⢈⠀⠠⠀⣂⠄⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠡⠔⣀⠠⠀⢀⡍⠀⠀⢩⡀⠀⠄⣀⠢⠌⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⢀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠈⠚⠐⠤⠐⠆⠤⠂⠓⠁⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⢸⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⢀⡠⠜⠤⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠊⠁⠀⠀⠀⠀⠉⠂⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    └────────────────────────────────────────┘
```

*See [Examples: isosurface](examples.md#isosurface) for the complete runnable program.*

## polarplot

```cpp
Plot polarplot(const std::vector<double>& theta, const std::vector<double>& r,
               const Options& o, bool degrees, int num_rad_lab,
               double ang_rad_lab, bool scatter);
```

`degrees` labels the angular axis in degrees, `num_rad_lab` is the number of
radial labels, `ang_rad_lab` their angular offset, `scatter` draws points
instead of a line.

```
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀polarplot⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀90°⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⡤⠤⠒⠒⠉⠉⠉⠉⠉⡏⠉⠉⠉⠉⠓⠒⠦⠤⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⢀⡤⠒⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠒⠤⡀⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⡠⠞⠓⢄⠀⠀⠀⠀⠀⠀⠀⣀⣀⣀⣀⣀⣇⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠜2⢄⠀⠀⠀⠀⠀   
        ⠀⠀⠀⣠⠊⠀⠀⠀⠀⠉⠢⣀⠤⠒⠉⠉⠀⠀⠀⠀⠀⡇⠀⠉⠑⠒⢄⡀⠀⠀⢀⡠⠊⠁⠀⠀⠀⠱⣄⠀⠀⠀   
        ⠀⠀⡴⠁⠀⠀⠀⠀⢀⡠⠊⠀⠑⠤⡀⠀⠀⠀⠀⠀⠀⡇⠀⠀⠀⠀⠀⠈1⡔⠁⠀⠀⠀⠀⠀⠀⠀⠈⢦⠀⠀   
        ⠀⡸⠁⠀⠀⠀⠀⡰⠁⠀⠀⠀⠀⠀⠈⠒⢄⠀⠀⠀⠀⡇⠀⠀⠀⢀⠔⠊⠀⠈⢢⠀⠀⠀⠀⠀⠀⠀⠀⠈⣇⠀   
        ⠀⡇⠀⠀⠀⠀⡰⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⡩⠶⣒⠢⣇⢀⡠⠊⠁⠀⠀⠀⠀⠘⡄⠀⠀⠀⠀⠀⠀⠀⠀⢸⠀   
   180° ⠀⡧⠤⠤⠤⠤⡧⠤⠤⠤⠤⠤⠤⠤⠤⢤⠮⠤⠤⠤⡵0⡥⠤⠤⠤⠤⠤⠤⠤⢴⠥⠤⠤⠤⠤⠤⠤⠤⠤⢼⠀ 0°
        ⠀⡇⠀⠀⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀⠘⡄⢀⠔⠊⠀⡇⠈⠒⢄⠀⠀⠀⠀⢠⠊⠀⠀⠀⠀⠀⠀⠀⠀⠀⣾⠀   
        ⠀⢱⡀⠀⠀⠀⢣⠀⠀⠀⠀⠀⠀⠀⢀⡠⠛⠥⣀⠀⠀⡇⠀⠀⠀⠉⢢⣠⠔⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⣸⡏⠀   
        ⠀⠀⠳⡀⠀⠀⠀⠣⡀⠀⠀⠀⡠⠔⠁⠀⠀⠀⠀⠉⠉⡗⠒⠒⠒⠉⠁⠀⠑⠤⡀⠀⠀⠀⠀⠀⠀⢀⢔⠟⠀⠀   
        ⠀⠀⠀⠙⢄⠀⠀⠀⠈⢆⠔⠊⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀⠈⠒⢄⠀⠀⣀⡠⡳⠋⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠑⢦⡠⠊⠁⠑⠢⢄⡀⠀⠀⠀⠀⠀⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡠⠝⢪⡤⠊⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⠈⠓⠤⣀⠀⠀⠈⠑⠢⠤⢄⣀⣀⠀⡇⠀⣀⣀⣀⣀⡠⠤⠒⠒⣉⠤⠒⠁⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠓⠒⠤⠤⣀⣀⣀⣀⣉⣏⣉⣀⣀⣀⡤⠤⠖⠒⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀270°⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
```

*See [Examples: polarplot](examples.md#polarplot) for the complete runnable program.*

## spy

```cpp
struct SpyData {
    int nrow = 0, ncol = 0;
    std::vector<int> rows, cols;
    std::vector<double> vals;
};

Plot spy(const SpyData& d, const Options& o, bool show_zeros);
```

Sparsity pattern of a matrix; `o.maxwidth` / `o.maxheight` cap the canvas.
`show_zeros = false` colors positive entries red and negative entries blue.

```
      ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀spy⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀    
      ┌─────────────────────────┐    
   20 │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠠⢀⠠⠐⠀⠀⡀⠀⠀⠀│ > 0
      │⠀⠈⠀⠀⠀⠀⠀⠂⠀⠀⠀⠀⢠⠠⠐⠈⠀⠀⠀⠀⠀⠀⠀⠀⠀│ < 0
      │⠀⠀⠀⠀⠀⠀⠀⠀⢀⠢⠐⠈⠀⠀⠠⠀⠀⠀⠀⠀⡀⠀⠀⠀⠀│    
      │⠈⠀⠀⠀⢀⠠⠒⠈⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│    
    1 │⣀⠠⠘⠈⠀⠀⠀⠀⠂⠀⠀⠀⠀⠠⠀⠀⠀⠀⠀⡀⠀⠀⠀⠀⠀│    
      └─────────────────────────┘    
      ⠀1⠀⠀⠀⠀⠀⠀⠀⠀35 ≠ 0⠀⠀⠀⠀⠀⠀⠀⠀50⠀
```

*See [Examples: spy](examples.md#spy) for the complete runnable program.*

## imageplot

```cpp
struct ImageData { int h, w; std::vector<std::uint8_t> rgb; };  // row-major RGB

Plot imageplot(const ImageData& img, const Options& o);
```

Encodes the image as `▀` cells with the upper pixel as foreground and the
lower one as background (XTermColors' `SmallBlocks` encoder), framed with
`border = :corners`. `o.width` / `o.height` cap the encoded grid in cells
(minimum 5, as in XTermColors); the image is repeatedly halved with a 2×2
average until it fits. A trailing odd row keeps only the upper pixel.

Julia's version delegates to `ImageInTerminal` (sixel when available); this
port always uses the half-block encoding, so no terminal protocol is needed.

```
             imageplot         
    ┌                        ┐ 
     ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀  
     ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀  
     ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀  
     ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀  
     ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀  
     ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀  
     ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀  
     ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀  
    └                        ┘
```

*See [Examples: imageplot](examples.md#imageplot) for the complete runnable program.*

