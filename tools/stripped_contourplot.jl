function contourplot(
        x::AbstractVector,
        y::AbstractVector,
        A::Union{Function, AbstractMatrix};
        canvas::Type = KEYWORDS.canvas,
        colormap = KEYWORDS.colormap,
        kw...,
    )
    pkw, okw = split_plot_kw(kw)
    plot = Plot(
        extrema(x) |> collect,
        extrema(y) |> collect,
        nothing,
        canvas;
        colorbar = true,
        blend = false,
        grid = false,
        colormap,
        pkw...,
    )
    A isa Function && (A = A.(x', y))
    return contourplot!(plot, x, y, A; colormap, okw...)
end
@doc (@doc contourplot) function contourplot!(
        plot::Plot{<:Canvas},
        x::AbstractVector,
        y::AbstractVector,
        A::AbstractMatrix;
        name::AbstractString = KEYWORDS.name,
        colormap = KEYWORDS.colormap,
        zlim = KEYWORDS.zlim,
        levels::Integer = 3,
    )
    isempty(name) || label!(plot, :r, string(name))
    mA, MA = nanless_extrema(A)
    plot.cmap.lim = (mh, Mh) = is_auto(zlim) ? (mA, MA) : zlim
    plot.cmap.callback = callback = colormap_callback(colormap)
    for cl in Contour.levels(Contour.contours(y, x, A, levels))
        color = callback(Contour.level(cl), mh, Mh)
        for line in Contour.lines(cl)
            yi, xi = Contour.coordinates(line)
            lineplot!(plot, xi, yi; color)
        end
    end
    return plot
end
contourplot(A::AbstractMatrix; kw...) =
    contourplot(axes(A, 2) |> collect, axes(A, 1) |> reverse |> collect, A; kw...)