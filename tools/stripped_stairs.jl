stairs(X::AbstractVector, Y::AbstractVector; style::Symbol = :post, kw...) =
    lineplot(compute_stair_lines(X, Y, style)...; kw...)
@doc (@doc stairs) stairs!(
    plot::Plot{<:Canvas},
    X::AbstractVector,
    Y::AbstractVector;
    style::Symbol = :post,
    kw...,
) = lineplot!(plot, compute_stair_lines(X, Y, style)...; kw...)
function compute_stair_lines(X::AbstractVector, Y::AbstractVector, style::Symbol)
    o = 0
    x_vex = similar(X, 2length(X) - 1)
    y_vex = similar(Y, 2length(Y) - 1)
    x_vex[1] = first(X)
    y_vex[1] = first(Y)
    if style ≡ :post
        for i in 2:length(X)
            x_vex[i + o + 1] = x_vex[i + o] = X[i]
            y_vex[i + o] = Y[i - 1]
            y_vex[i + o + 1] = Y[i]
            o += 1
        end
    elseif style ≡ :pre
        for i in 2:length(X)
            x_vex[i + o] = X[i - 1]
            x_vex[i + o + 1] = X[i]
            y_vex[i + o + 1] = y_vex[i + o] = Y[i]
            o += 1
        end
    end
    return x_vex, y_vex
end