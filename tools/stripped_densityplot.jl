function densityplot(
        x::AbstractVector,
        y::AbstractVector;
        dscale::Union{Symbol, Function} = :identity,
        kw...,
    )
    pkw, okw = split_plot_kw(kw)
    plot = Plot(
        x,
        y,
        nothing,
        DensityCanvas;
        canvas_kw = (; dscale = scale_callback(dscale)),
        grid = false,
        pkw...,
    )
    return scatterplot!(plot, x, y; okw...)
end
@doc (@doc densityplot) densityplot!(
    plot::Plot{<:DensityCanvas},
    x::AbstractVector,
    y::AbstractVector;
    kw...,
) = scatterplot!(plot, x, y; kw...)