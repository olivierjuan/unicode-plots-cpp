struct Plot{T <: GraphicsArea, E, F}
    graphics::T
    projection::MVP{E, F}
    autocolor::RefValue{Int}
    series::RefValue{Int}
    title::RefValue{String}
    xlabel::RefValue{String}
    ylabel::RefValue{String}
    zlabel::RefValue{String}
    margin::RefValue{Int}
    padding::RefValue{Int}
    unicode_exponent::RefValue{Bool}
    thousands_separator::RefValue{Char}
    border::RefValue{Symbol}
    compact_labels::RefValue{Bool}
    compact::RefValue{Bool}
    labels::RefValue{Bool}
    labels_left::Dict{Int, String}
    labels_right::Dict{Int, String}
    colors_left::Dict{Int, ColorType}
    colors_right::Dict{Int, ColorType}
    decorations::Dict{Symbol, String}
    colors_deco::Dict{Symbol, ColorType}
    cmap::ColorMap
end
function Plot(
        graphics::T;
        title::AbstractString = PLOT_KEYWORDS.title,
        xlabel::AbstractString = PLOT_KEYWORDS.xlabel,
        ylabel::AbstractString = PLOT_KEYWORDS.ylabel,
        zlabel::AbstractString = PLOT_KEYWORDS.zlabel,
        unicode_exponent::Bool = PLOT_KEYWORDS.unicode_exponent,
        thousands_separator::Char = PLOT_KEYWORDS.thousands_separator,
        border::Symbol = PLOT_KEYWORDS.border,
        compact_labels::Bool = PLOT_KEYWORDS.compact_labels,
        compact::Bool = PLOT_KEYWORDS.compact,
        margin::Integer = PLOT_KEYWORDS.margin,
        padding::Integer = PLOT_KEYWORDS.padding,
        labels::Bool = PLOT_KEYWORDS.labels,
        colorbar::Bool = PLOT_KEYWORDS.colorbar,
        colorbar_border::Symbol = PLOT_KEYWORDS.colorbar_border,
        colorbar_lim = PLOT_KEYWORDS.colorbar_lim,
        colormap::Any = PLOT_KEYWORDS.colormap,
        projection::Union{Nothing, MVP} = nothing,
        ignored...,
    ) where {T <: GraphicsArea}
    margin < 0 && throw(ArgumentError("`margin` must be ≥ 0"))
    padding < 0 && throw(ArgumentError("`padding` must be ≥ 0"))
    if compact  # save space
        margin = padding = 0
        compact_labels = true
    end
    projection = something(projection, MVP())
    E = Val{is_enabled(projection)}
    F = typeof(projection.dist)
    return Plot{T, E, F}(
        graphics,
        projection,
        Ref(0),
        Ref(0),
        Ref(string(title)),
        Ref(string(xlabel)),
        Ref(string(ylabel)),
        Ref(string(zlabel)),
        Ref(Int(margin)),
        Ref(Int(padding)),
        Ref(unicode_exponent),
        Ref(thousands_separator),
        Ref(border),
        Ref(compact_labels),
        Ref(compact),
        Ref(labels && graphics.visible),
        Dict{Int, String}(),
        Dict{Int, String}(),
        Dict{Int, ColorType}(),
        Dict{Int, ColorType}(),
        Dict{Symbol, String}(),
        Dict{Symbol, ColorType}(),
        ColorMap(colorbar_border, colorbar, colorbar_lim, colormap_callback(colormap)),
    )
end
function validate_input(x::AbstractVector, y::AbstractVector, z::AbstractVector)
    (nx = length(x)) == (ny = length(y)) == (nz = length(z)) ||
        throw(DimensionMismatch("`x`, `y` and `z` must have same length"))
    return if nx == ny == nz == 0
        x, y, z
    else
        idx =
            BitVector(map((i, j, k) -> isfinite(i) && isfinite(j) && isfinite(k), x, y, z))
        x[idx], y[idx], z[idx]
    end
end
function validate_input(x::AbstractVector, y::AbstractVector, z::Nothing)
    (nx = length(x)) == (ny = length(y)) ||
        throw(DimensionMismatch("`x` and `y` must have same length"))
    return if nx == ny == 0
        x, y, z
    else
        idx = BitVector(map((i, j) -> isfinite(i) && isfinite(j), x, y))
        x[idx], y[idx], z
    end
end
function plot_size(; max_width_ylims_labels = 0, kw...)
    height = get(kw, :height, PLOT_KEYWORDS.height)
    width = get(kw, :width, PLOT_KEYWORDS.width)
    ylabel = get(kw, :ylabel, PLOT_KEYWORDS.ylabel)
    title = get(kw, :title, PLOT_KEYWORDS.title)
    margin = get(kw, :margin, PLOT_KEYWORDS.margin)
    padding = get(kw, :padding, PLOT_KEYWORDS.padding)
    compact_labels = get(kw, :compact_labels, PLOT_KEYWORDS.compact_labels)
    borders = 2  # add spaces for 2x border
    len_ylab = length(ylabel)
    width_labels = if compact_labels
        max(len_ylab, max_width_ylims_labels)
    else
        len_ylab + (len_ylab > 0 ? 1 : 0) + max_width_ylims_labels  # one space in-between
    end
    height_offset = (
        1 +  # xticks line
            1 +  # forced newline
            1  # `julia>` prompt
    )
    return (
        something(
            height ≡ :auto ?
                displaysize(stdout)[1] - height_offset - borders - (isempty(title) ? 0 : 1) :
                height,
            DEFAULT_HEIGHT[],
        ),
        something(
            width ≡ :auto ?
                displaysize(stdout)[2] - margin - 2padding - width_labels - borders : width,
            DEFAULT_WIDTH[],
        ),
    )
end
function axis_label(mvp, dat, lim, scale, flip, unicode_exponent, thousands_separator)
    base = scale isa Symbol ? get(BASES, scale, nothing) : nothing
    min_val, max_val = if is_enabled(mvp)
        autolims(lim)
    else
        extend_limits(dat, lim, base ≡ nothing ? identity : scale)
    end
    min_lab = nice_repr(min_val, unicode_exponent, thousands_separator)
    max_lab = nice_repr(max_val, unicode_exponent, thousands_separator)
    if base ≢ nothing
        if unicode_exponent
            min_lab = superscript(min_lab)
            max_lab = superscript(max_lab)
        end
        base_str = base * (unicode_exponent ? "" : "^")
        min_lab, max_lab = base_str * min_lab, base_str * max_lab
    end
    return flip ? (max_lab, min_lab) : (min_lab, max_lab)
end
Plot(; kw...) = Plot(Float64[], Float64[]; kw...)
function Plot(
        x::AbstractVector,
        y::AbstractVector,
        z::Union{AbstractVector, Nothing} = nothing,
        canvas::Type{<:Canvas} = BrailleCanvas;
        title::AbstractString = PLOT_KEYWORDS.title,
        xlabel::AbstractString = PLOT_KEYWORDS.xlabel,
        ylabel::AbstractString = PLOT_KEYWORDS.ylabel,
        zlabel::AbstractString = PLOT_KEYWORDS.zlabel,
        unicode_exponent::Bool = PLOT_KEYWORDS.unicode_exponent,
        thousands_separator::Char = PLOT_KEYWORDS.thousands_separator,
        xscale::Union{Symbol, Function} = PLOT_KEYWORDS.xscale,
        yscale::Union{Symbol, Function} = PLOT_KEYWORDS.yscale,
        height::Union{Integer, Nothing, Symbol} = nothing,
        width::Union{Integer, Nothing, Symbol} = nothing,
        border::Symbol = PLOT_KEYWORDS.border,
        compact_labels::Bool = PLOT_KEYWORDS.compact_labels,
        compact::Bool = PLOT_KEYWORDS.compact,
        blend::Bool = PLOT_KEYWORDS.blend,
        xlim = PLOT_KEYWORDS.xlim,
        ylim = PLOT_KEYWORDS.ylim,
        margin::Integer = PLOT_KEYWORDS.margin,
        padding::Integer = PLOT_KEYWORDS.padding,
        labels::Bool = PLOT_KEYWORDS.labels,
        colorbar::Bool = PLOT_KEYWORDS.colorbar,
        colorbar_border::Symbol = PLOT_KEYWORDS.colorbar_border,
        colorbar_lim = PLOT_KEYWORDS.colorbar_lim,
        colormap::Any = PLOT_KEYWORDS.colormap,
        grid::Bool = PLOT_KEYWORDS.grid,
        yticks::Bool = PLOT_KEYWORDS.yticks,
        xticks::Bool = PLOT_KEYWORDS.xticks,
        min_height::Integer = PLOT_KEYWORDS.min_height,
        min_width::Integer = PLOT_KEYWORDS.min_width,
        yflip::Bool = PLOT_KEYWORDS.yflip,
        xflip::Bool = PLOT_KEYWORDS.xflip,
        projection::Union{Nothing, Symbol, MVP} = nothing,
        axes3d = PLOT_KEYWORDS.axes3d,
        canvas_kw = PLOT_KEYWORDS.canvas_kw,
        kw...,
    )
    length(xlim) == length(ylim) == 2 ||
        throw(ArgumentError("`xlim` and `ylim` must be tuples or vectors of length 2"))
    x, y, z = validate_input(x, y, z)
    mvp = create_MVP(projection, x, y, z; kw...)
    xlim, ylim = unitless.(xlim), unitless.(ylim)
    max_width_ylims_labels = 0
    if xticks
        lab_x_bl, lab_x_br = axis_label(mvp, x, xlim, xscale, xflip, unicode_exponent, thousands_separator)
    end
    if yticks
        lab_y_lt, lab_y_lb = axis_label(mvp, y, ylim, yscale, yflip, unicode_exponent, thousands_separator)
        max_width_ylims_labels = max(length(lab_y_lt), length(lab_y_lb))
    end
    if compact  # save space
        margin = padding = 0
        compact_labels = true
    end
    height, width = plot_size(;
        max_width_ylims_labels,
        height,
        width,
        title,
        ylabel,
        compact_labels,
        margin,
        padding,
        kw...,
    )
    (visible = width ≥ 0) && (width = max(width, min_width))
    height = max(height, min_height)
    (mx, Mx), (my, My) = if is_enabled(mvp)
        (scale_callback(xscale) ≢ identity || scale_callback(yscale) ≢ identity) &&
            throw(ArgumentError("`xscale` or `yscale` are unsupported in 3D"))
        grid = blend = false
        autolims(xlim), autolims(ylim)
    else
        extend_limits(x, xlim, xscale), extend_limits(y, ylim, yscale)
    end
    can = canvas(
        height,
        width;
        origin_y = my,
        origin_x = mx,
        height = My - my,
        width = Mx - mx,
        blend,
        visible,
        yscale,
        xscale,
        yflip,
        xflip,
        canvas_kw...,
    )
    plot = Plot(
        can;
        title,
        margin,
        padding,
        border,
        compact_labels,
        compact,
        labels,
        xlabel,
        ylabel,
        zlabel,
        colormap,
        colorbar,
        colorbar_border,
        colorbar_lim,
        unicode_exponent,
        thousands_separator,
        projection = mvp,
    )
    bc = BORDER_COLOR[]
    if xticks
        label!(plot, :bl, lab_x_bl; color = bc)
        label!(plot, :br, lab_x_br; color = bc)
    end
    if yticks
        label!(plot, :l, nrows(can), lab_y_lt; color = bc)
        label!(plot, :l, 1, lab_y_lb; color = bc)
    end
    if grid && (scale_callback(xscale) ≡ identity && scale_callback(yscale) ≡ identity)
        my < 0 < My && lines!(plot, mx, 0.0, Mx, 0.0)
        mx < 0 < Mx && lines!(plot, 0.0, my, 0.0, My)
    end
    (is_enabled(mvp) && axes3d) && draw_axes!(plot, 0.8 * mx, 0.8 * my, nothing)
    return plot
end
function next_color!(plot::Plot)
    next_idx = plot.autocolor[] + 1
    next_color = COLOR_CYCLE[][next_idx]
    plot.autocolor[] = next_idx % length(COLOR_CYCLE[])
    return next_color
end
@inline title(plot::Plot) = plot.title[]
function title!(plot::Plot, title::AbstractString)
    plot.title[] = title
    return plot
end
@inline xlabel(plot::Plot) = plot.xlabel[]
function xlabel!(plot::Plot, xlabel::AbstractString)
    plot.xlabel[] = xlabel
    return plot
end
@inline ylabel(plot::Plot) = plot.ylabel[]
function ylabel!(plot::Plot, ylabel::AbstractString)
    plot.ylabel[] = ylabel
    return plot
end
@inline zlabel(plot::Plot) = plot.zlabel[]
function zlabel!(plot::Plot, zlabel::AbstractString)
    plot.zlabel[] = zlabel
    return plot
end
function label!(plot::Plot, loc::Symbol, value::AbstractString, color::UserColorType)
    loc ∈ (:t, :b, :l, :r, :tl, :tr, :bl, :br) || throw(
        ArgumentError("unknown location $loc: try one of these :tl :t :tr :bl :b :br"),
    )
    if loc ≡ :l || loc ≡ :r
        for row in 1:nrows(plot.graphics)
            if loc ≡ :l
                if !haskey(plot.labels_left, row) || isempty(plot.labels_left[row])
                    plot.labels_left[row] = value
                    plot.colors_left[row] = ansi_color(color)
                    break
                end
            elseif loc ≡ :r
                if !haskey(plot.labels_right, row) || isempty(plot.labels_right[row])
                    plot.labels_right[row] = value
                    plot.colors_right[row] = ansi_color(color)
                    break
                end
            end
        end
    else
        plot.decorations[loc] = value
        plot.colors_deco[loc] = ansi_color(color)
    end
    return plot
end
label!(plot::Plot, loc::Symbol, value::AbstractString; color::UserColorType = :normal) =
    label!(plot, loc, value, color)
function label!(
        plot::Plot,
        loc::Symbol,
        row::Integer,
        value::AbstractString,
        color::UserColorType,
    )
    if loc ≡ :l
        plot.labels_left[row] = value
        plot.colors_left[row] = ansi_color(color)
    elseif loc ≡ :r
        plot.labels_right[row] = value
        plot.colors_right[row] = ansi_color(color)
    else
        throw(ArgumentError("unknown location $loc, try `:l` or `:r` instead"))
    end
    return plot
end
label!(
    plot::Plot,
    loc::Symbol,
    row::Integer,
    value::AbstractString;
    color::UserColorType = :normal,
) = label!(plot, loc, row, value, color)
function annotate!(
        plot::Plot{<:Canvas},
        x::Number,
        y::Number,
        text::Union{AbstractChar, AbstractString};
        color = :normal,
        kw...,
    )
    color = color ≡ :auto ? next_color!(plot) : color
    annotate!(
        plot.graphics,
        x,
        y,
        text,
        ansi_color(color),
        blend_colors(plot.graphics, color);
        kw...,
    )
    return plot
end
transform(tr, args...) = args  # catch all
transform(tr::MVP{Val{false}}, x, y, args...) = (x, y, args...)
transform(tr::MVP{Val{false}}, x, y, ::Nothing, args...) = (x, y, args...)  # drop z
transform(tr::MVP{Val{true}}, x, y, z::Union{AbstractVector, Number}, args...) =
    (tr(vcat(x', y', z', ones(1, length(x))))..., args...)
function lines!(plot::Plot{<:Canvas}, args...; kw...)
    lines!(plot.graphics, transform(plot.projection, args...)...; kw...)
    return plot
end
function pixel!(plot::Plot{<:Canvas}, args...; kw...)
    pixel!(plot.graphics, transform(plot.projection, args...)...; kw...)
    return plot
end
function points!(plot::Plot{<:Canvas}, args...; kw...)
    points!(plot.graphics, transform(plot.projection, args...)...; kw...)
    return plot
end